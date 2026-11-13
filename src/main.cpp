#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

const bool REVERSE_ACCELERATE = true;
const bool REVERSE_TURN       = false;    

const int MIN_PWM = 120;

const float STEERING_SENSITIVITY = 0.8f;

// Channe A - Lewy silnik
const int PIN_ENA = 25;
const int PIN_IN1 = 26;
const int PIN_IN2 = 27;

// Channe B - Prawy silnik
const int PIN_IN3 = 14;
const int PIN_IN4 = 12;
const int PIN_ENB = 13;

const int PWM_FREQ = 5000;
const int PWM_RES  = 8;

unsigned long lastRecvTime = 0;
const unsigned long FAILSAFE_TIMEOUT = 500;

typedef struct struct_message {
  int16_t steer;      // X: -100 to 100
  int16_t throttle;   // Y: -100 to 100
  uint8_t servoAngle; 
  bool button;        
} struct_message;

struct_message incomingData;

void writePWM(int pin, int channel, int duty) {
  duty = constrain(duty, 0, 255);
#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 0, 0)
  ledcWrite(pin, duty);
#else
  ledcWrite(channel, duty);
#endif
}

void setMotor(int pinIN1, int pinIN2, int pinEN, int pwmChannel, int speedPct) {
  int setPct = constrain(speedPct, -100, 100);

  if (setPct == 0) {
    digitalWrite(pinIN1, LOW);
    digitalWrite(pinIN2, LOW); 
    writePWM(pinEN, pwmChannel, 0); 
    return;
  }

  int pwmVal = map(abs(setPct), 1, 100, MIN_PWM, 255);

  if (setPct > 0) {
    digitalWrite(pinIN1, HIGH);
    digitalWrite(pinIN2, LOW);
  } else {
    digitalWrite(pinIN1, LOW);
    digitalWrite(pinIN2, HIGH);
  }

  writePWM(pinEN, pwmChannel, pwmVal);
}

void calculateDifferentialDrive(int accelerate, int turn, int &leftWheel, int &rightWheel) {
  if (abs(accelerate) < 10) {
    leftWheel  = turn;
    rightWheel = -turn;
    return;
  }

  int turnCorrection = turn * STEERING_SENSITIVITY;

  if (accelerate > 0) {
    leftWheel  = accelerate + turnCorrection;
    rightWheel = accelerate - turnCorrection;
  } else {
    leftWheel  = accelerate - turnCorrection;
    rightWheel = accelerate + turnCorrection;
  }

  int maxVal = max(abs(leftWheel), abs(rightWheel));

  if (maxVal > 100) {
    leftWheel  = (leftWheel * 100) / maxVal;
    rightWheel = (rightWheel * 100) / maxVal;
  }
}

#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 0, 0)
void OnDataRecv(const esp_now_recv_info_t * info, const uint8_t *data, int len) {
#else
void OnDataRecv(const uint8_t * mac, const uint8_t *data, int len) {
#endif
  if (len == sizeof(incomingData)) {
    memcpy(&incomingData, data, sizeof(incomingData));
    lastRecvTime = millis();
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);
  pinMode(PIN_IN3, OUTPUT);
  pinMode(PIN_IN4, OUTPUT);

#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 0, 0)
  ledcAttach(PIN_ENA, PWM_FREQ, PWM_RES);
  ledcAttach(PIN_ENB, PWM_FREQ, PWM_RES);
#else
  ledcSetup(0, PWM_FREQ, PWM_RES);
  ledcAttachPin(PIN_ENA, 0);
  ledcSetup(1, PWM_FREQ, PWM_RES);
  ledcAttachPin(PIN_ENB, 1);
#endif

  setMotor(PIN_IN1, PIN_IN2, PIN_ENA, 0, 0);
  setMotor(PIN_IN3, PIN_IN4, PIN_ENB, 1, 0);

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW initialization error!");
    return;
  }
  esp_now_register_recv_cb(OnDataRecv);

  Serial.println("2WD receiver ready!");
}

void loop() {
  if (millis() - lastRecvTime > FAILSAFE_TIMEOUT) {
    setMotor(PIN_IN1, PIN_IN2, PIN_ENA, 0, 0);
    setMotor(PIN_IN3, PIN_IN4, PIN_ENB, 1, 0);
    return;
  }

  int accelerate = REVERSE_ACCELERATE ? -incomingData.throttle : incomingData.throttle;
  int turn       = REVERSE_TURN       ? -incomingData.steer    : incomingData.steer;

  int leftWheel  = 0;
  int rightWheel = 0;

  calculateDifferentialDrive(accelerate, turn, leftWheel, rightWheel);

  setMotor(PIN_IN1, PIN_IN2, PIN_ENA, 0, leftWheel);
  setMotor(PIN_IN3, PIN_IN4, PIN_ENB, 1, rightWheel);

  Serial.printf("Analog [Accelerate:%4d, Turn:%4d]  ===>  Motors [LEFT:%4d%% | RIGHT:%4d%%]\n", 
                accelerate, turn, leftWheel, rightWheel);

  delay(20);
}