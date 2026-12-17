# A.R.N.I — robot zdalnie sterowany na ESP32

Dwukołowy robot zdalnie sterowany przez **ESP-NOW**, wyposażony w mechanizm ramienia na serwie **SG90** oraz odtwarzacz efektów dźwiękowych MP3 z karty microSD przez wzmacniacz I2S **MAX98357A**.

> [!TIP]
> **Pełna dokumentacja projektu (schematy, instrukcja uruchomienia, BOM):** [Otwórz A.R.N.I Wiki (GitHub Pages)](https://kolo-naukowe-informatyki-wspolczesnej.github.io/A.R.N.I-Wiki/)

## Potrzebne komponenty
- **ESP32** (klasyczne, np. NodeMCU-32)
- Sterownik silników **L298N**
- **2x silniki TT** (żółte) + koła + **2x kondensator ceramiczny 100 nF** (wlutowane między styki każdego silnika do tłumienia zakłóceń)
- Zewnętrzne źródło zasilania: koszyk na baterie **8xAA** (~12 V) *(koszyk 4xAA jest za słaby)*
- Przetwornica step-down **MP1584EN** (wyregulowana na **5,0 V – 5,1 V**)
- Złączki **WAGO** do rozprowadzenia zasilania (`+5V` i `GND`) 
- Serwo **SG90**
- Moduł czytnika kart microSD (SPI) + karta sformatowana w **FAT32** z plikiem `/song.mp3`
- Wzmacniacz audio I2S **MAX98357A** + głośnik (np. 3 W)

---

## Zasilanie i rozprowadzenie szyn (WAGO)

W robocie **A.R.N.I** zasilanie silników (12 V) jest oddzielone od zasilania elektroniki (5 V), aby uniknąć restartów ESP32 przy ruszaniu, pracy serwa i odtwarzaniu dźwięku.

1. **Linia 12 V (z koszyka 8xAA):**
   - Czerwony przewód (`+12V`) trafia bezpośrednio na zacisk **`+12V` w L298N** oraz na wejście **`IN+` przetwornicy MP1584EN**.
   - **WAŻNE:** Zworka **5V Enable** na płytce L298N musi być **ZDJĘTA** (logikę L298N zasilamy z przetwornicy, a nie z wbudowanego stabilizatora).
   - Połączenia można wygodnie rozprowadzić na złączkach WAGO.

2. **Szyna `+5V` (złączka WAGO podłączona do `OUT+` przetwornicy MP1584EN):**
   *Przed podłączeniem czegokolwiek wyreguluj przetwornicę multimetrem na **5,0 V – 5,1 V** (daje to równe ~`5,0 V` bezpośrednio na pinach ESP32 po uwzględnieniu spadku na przewodach).* Do tej szyny podłączasz:
   - **ESP32** → pin **`VIN`** (lub `5V`) *(UWAGA: wypnij ten kabel na czas wgrywania kodu lub używania Serial Monitora przez USB!)*
   - **L298N** → zacisk **`+5V`** (zasilanie logiki przy zdjętej zworce 5V Enable)
   - **Serwo SG90** → **czerwony** przewód (środkowy)
   - **Czytnik kart SD** → pin **`+5V`** *(pin `+3.3V` zostaje całkowicie pusty!)*
   - **Wzmacniacz MAX98357A** → pin **`Vin`**

3. **Wspólna masa `GND` (złączki WAGO):**
   Wszystkie masy w układzie muszą być ze sobą połączone:
   - Czarny przewód z koszyka 8xAA
   - `IN-` oraz `OUT-` z przetwornicy MP1584EN
   - `GND` z ESP32 *(musi pozostać wpięty nawet podczas testów przez USB)*
   - `GND` z L298N
   - **Brązowy** przewód z serwa SG90
   - `GND` z czytnika kart SD (wystarczy jeden z dwóch pinów GND)
   - `GND` ze wzmacniacza MAX98357A

---

## Podłączenie ESP32 do L298N *(Lewa listwa ESP32)*

| L298N      | ESP32    | Opis                                                                               |
|------------|----------|------------------------------------------------------------------------------------|
| ENA        | GPIO 32  | Regulacja prędkości (PWM, kanał 4) dla Kanału A                                    |
| IN1        | GPIO 33  | Sterowanie kierunkiem obrotów Kanału A                                             |
| IN2        | GPIO 25  | Sterowanie kierunkiem obrotów Kanału A                                             |
| IN3        | GPIO 26  | Sterowanie kierunkiem obrotów Kanału B                                             |
| IN4        | GPIO 27  | Sterowanie kierunkiem obrotów Kanału B                                             |
| ENB        | GPIO 13  | Regulacja prędkości (PWM, kanał 5) dla Kanału B                                    |
| Zacisk GND | WAGO GND | Wspólna masa — niezbędna, aby sygnały sterujące z ESP32 były poprawnie odczytywane |

---

## Podłączenie silników

**WAŻNE:** Podłącz przewody dokładnie w poniższej kolejności, aby oba koła obracały się w tę samą stronę podczas jazdy na wprost. Między blaszkami zasilającymi każdego silnika dolutowany jest kondensator ceramiczny **100 nF**.

**Kanał A (lewy silnik)**
| Silnik         | L298N       |
|----------------|-------------|
| Czerwony kabel | Zacisk OUT1 |
| Czarny kabel   | Zacisk OUT2 |

**Kanał B (prawy silnik)**
| Silnik         | L298N       |
|----------------|-------------|
| Czerwony kabel | Zacisk OUT3 |
| Czarny kabel   | Zacisk OUT4 |

---

## Podłączenie serwa SG90 *(Lewa listwa ESP32)*

| Przewód serwa              | Gdzie podłączyć | Opis                                   |
|----------------------------|-----------------|----------------------------------------|
| **Żółty** (ze strzałką)    | ESP32 `GPIO 15` | Sygnał PWM (osobny Timer 0 w kodzie)   |
| **Czerwony** (środkowy)    | WAGO `+5V`      | Zasilanie z przetwornicy MP1584EN      |
| **Brązowy**                | WAGO `GND`      | Wspólna masa                           |

---

## Podłączenie czytnika kart SD (SPI) *(Prawa listwa ESP32)*

Karta pamięci musi być sformatowana jako **FAT32**, a plik dźwiękowy nazwany dokładnie `song.mp3` w głównym katalogu karty (zgodnie ze stałą `AUDIO_FILE` w `config.h`).

| Pin na czytniku SD | Gdzie podłączyć | Opis                                               |
|--------------------|-----------------|----------------------------------------------------|
| **+5V**            | WAGO `+5V`      | Zasilanie modułu (używa wbudowanego stabilizatora) |
| **+3.3V**          | *Zostaw pusty*  | Nie podłączać jednocześnie z +5V                   |
| **GND**            | WAGO `GND`      | Wspólna masa (wystarczy jeden z dwóch pinów GND)   |
| **CS**             | ESP32 `GPIO 5`  | Chip Select                                        |
| **MOSI**           | ESP32 `GPIO 23` | Master Out Slave In                                |
| **MISO**           | ESP32 `GPIO 19` | Master In Slave Out                                |
| **SCK**            | ESP32 `GPIO 18` | Zegar SPI                                          |

---

## Podłączenie wzmacniacza MAX98357A (I2S) i głośnika *(Prawa listwa ESP32)*

**UWAGA:** Nigdy nie zwieraj ze sobą przewodów głośnika (`+` i `-`) ani nie podłączaj żadnego z nich do masy `GND` — uszkodzi to wzmacniacz.

| Pin na MAX98357A | Gdzie podłączyć | Opis                                            |
|------------------|-----------------|-------------------------------------------------|
| **Vin**          | WAGO `+5V`      | Zasilanie wzmacniacza                           |
| **GND**          | WAGO `GND`      | Wspólna masa                                    |
| **BCLK**         | ESP32 `GPIO 17` | Zegar bitowy I2S (często opisany jako `TX2`)    |
| **LRC**          | ESP32 `GPIO 16` | Wybór kanału LRCLK (często opisany jako `RX2`)  |
| **DIN**          | ESP32 `GPIO 4`  | Dane audio                                      |
| **GAIN**         | *Zostaw pusty*  | Domyślne wzmocnienie 9 dB                       |
| **SD**           | *Zostaw pusty*  | Domyślnie aktywny (miksowanie L+R)              |
| **`+` / `-`**    | Głośnik         | Złącze śrubowe (czerwony do `+`, czarny do `-`) |

---

## Dodatkowe uwagi o zasilaniu L298N (ściągawka)
- **Minimalne napięcie do jazdy:** Układ L298N ma duży spadek napięcia (1,8 V – 4,9 V), więc przy zasilaniu 5 V–6 V silniki mogą nie mieć siły ruszyć. Najlepiej zasilać je napięciem **7,4 V – 12 V** (pakiet 8xAA).
- **Zworka 5V Enable:** Przy zasilaniu logiki z zewnętrznej przetwornicy (jak w tym projekcie), zworka **musi być zdjęta**. Zasilanie ESP32 z wbudowanego stabilizatora 78M05 w L298N powoduje restarty przy skokach poboru prądu Wi-Fi/ESP-NOW, dlatego używamy zewnętrznej przetwornicy MP1584EN.

## Schemat podłączenia 
![Schemat podłączenia](docs/schemta_podłączenia_robota.drawio.png)

## Schematy algorytmów

### Główny algorytm 
```mermaid
flowchart TD
    Start([Start odbiornika]) --> Setup["setup()<br/>- Serial (115200)<br/>- mechanism.begin() [Serwo na 90°]<br/>- robot.begin() [PWM silników]<br/>- audio.begin() [SD SPI + I2S + MP3]<br/>- radio.begin() [WiFi STA + ESP-NOW]"]
    Setup --> LoopStart

    subgraph Pętla główna [loop]
        LoopStart([Początek loop]) --> AudioUpd["audio.update()<br/>Dekodowanie kolejnej ramki MP3<br/>(jeśli gra, a koniec pliku -> stop)"]
        AudioUpd --> CheckTimer{"millis() - lastLoopTime<br/>< 20 ms?"}
        CheckTimer -- Tak --> LoopStart
        CheckTimer -- Nie --> UpdateTimer["lastLoopTime = millis()"]
        
        UpdateTimer --> CheckConn{"radio.isConnected()?<br/>(czas od paczki <= 500 ms)"}
        CheckConn -- Nie --> Failsafe["FAILSAFE: robot.stop()"] --> LoopStart
        CheckConn -- Tak --> GetData["data = radio.getData()"]
        
        GetData --> CheckBtn{"data.button == 1<br/>AND !lastButtonState<br/>AND !mechanism.isActive()?"}
        CheckBtn -- Tak --> TriggerMech["robot.stop()<br/>mechanism.trigger() [Serwo 0°, start 5s]<br/>audio.play('/song.mp3')"] --> SaveBtn
        CheckBtn -- Nie --> SaveBtn["lastButtonState = data.button"]
        
        SaveBtn --> UpdateMech{"mechanism.update()?<br/>(minęło 5000 ms?)"}
        UpdateMech -- Tak --> StopAudio["Serwo -> 90°, _isActive = false<br/>audio.stop()"] --> CheckActive
        UpdateMech -- Nie --> CheckActive{"mechanism.isActive()?"}
        
        CheckActive -- Tak --> LockDrive["robot.stop()<br/>(jazda zablokowana)"] --> PrintLog
        CheckActive -- Nie --> Drive["robot.drive(throttle, steer)"] --> PrintLog
        
        PrintLog["Serial.printf(...)"] --> LoopStart
    end

    RxInt(["Przerwanie WiFi: Receiver::onDataRecv()"]) --> CheckLen{"len == sizeof(ControlerData)?"}
    CheckLen -- Tak --> CopyData["memcpy do _incomingData<br/>_lastRecvTime = millis()"]
    CheckLen -- Nie --> Ignore(["Ignoruj paczkę"])
```

### Algorytm sterowania napędem
```mermaid
flowchart TD
    Start([Start: drive throttle, steer]) --> Invert["Uwzględnij flagi odwrócenia osi:<br/>accelerate = REVERSE_ACCELERATE ? -throttle : throttle<br/>turn = REVERSE_TURN ? -steer : steer"]
    Invert --> CheckDead{"abs(accelerate) < 10?"}
    
    CheckDead -- Tak --> Spin["Obrót w miejscu (czołgowy):<br/>targetLeft = turn<br/>targetRight = -turn"] --> Ramp
    
    CheckDead -- Nie --> CalcCorr["turnCorrection = turn * 0.8"]
    CalcCorr --> CheckDir{"accelerate > 0?<br/>(jazda do przodu)"}
    
    CheckDir -- Tak --> MixFwd["targetLeft = accelerate + turnCorrection<br/>targetRight = accelerate - turnCorrection"] --> Norm
    CheckDir -- Nie --> MixBwd["targetLeft = accelerate - turnCorrection<br/>targetRight = accelerate + turnCorrection"] --> Norm
    
    Norm{"max(|targetLeft|, |targetRight|) > 100?"}
    Norm -- Tak --> Scale["Skaluj proporcjonalnie do max 100%:<br/>target = (target * 100) / maxVal"] --> Ramp
    Norm -- Nie --> Ramp

    subgraph Ramp [Chassis::applyRamp dla obu kół]
        direction TD
        RStart["Porównaj current (_lastSpeed) z target"] --> RDirChange{"Zmiana kierunku?<br/>(przeciwne znaki)"}
        RDirChange -- Tak --> RBrake["Hamuj do 0 krokiem BRAKE_STEP"] --> RDone
        RDirChange -- Nie --> RStep["Zbliżaj się do target krokiem ACCEL_STEP"] --> RDone
        RDone["Zwróć nową prędkość"]
    end
    
    Ramp --> SetMotors["Zapisz _lastLeftSpeed, _lastRightSpeed<br/>Wywołaj Motor::setSpeed() dla obu kół"] --> MotorStart

    subgraph Motor [Motor::setSpeed dla każdego koła]
        MotorStart["Ogranicz speedPct do [-100, 100]"] --> IsZero{"setPct == 0?"}
        IsZero -- Tak --> MStop["IN1=LOW, IN2=LOW, PWM=0"]
        IsZero -- Nie --> MapPWM["pwmVal = map(|setPct|, 1..100 -> MIN_PWM..MAX_PWM)"]
        MapPWM --> MDir{"setPct > 0?"}
        MDir -- Tak --> MFwd["IN1=HIGH, IN2=LOW<br/>writePWM(pwmVal)"]
        MDir -- Nie --> MBwd["IN1=LOW, IN2=HIGH<br/>writePWM(pwmVal)"]
    end
```
