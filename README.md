# Robot oparty na esp 32

## Potrzebne jest:
- ESP32 (najlepiej klasyczne np. NodeMCU-32)
- L298N 
- zewnętrzne źródło zasilania (batery pack 4xAA średnio sobie daje radę)
- 2x śilniki TT (żółte)
- koła pod silniki

## Podłączenie ESP do L298N 
| L298N      | ESP     | Tłumaczenie                                      |
|------------|---------|--------------------------------------------------|
| ENA        | GPIO 25 | Regulacja prędkości (PWM) dla Kanału A           |
| IN1        | GPIO 25 | Sterowanie kierunkiem obrotów Kanału A           |
| IN2        | GPIO 27 | Sterowanie kierunkiem obrotów Kanału A           |
| ENB        | GPIO 13 | Regulacja prędkości (PWM) dla Kanału B           |
| IN3        | GPIO 14 | Sterowanie kierunkiem obrotów Kanału B           |
| IN4        | GPIO 12 | Sterowanie kierunkiem obrotów Kanału B           |
| Zacisk GND | GND     | Wspólna masa — niezbędna, aby sygnały sterujące </br >z ESP32 były poprawnie odczytywane przez L298N.  |

## Podłączenie zasilania do L298N

**WAŻNE 1 (Wybór złącza i zworka 5V Enable):** Przed podłączeniem źródła zasilania sprawdź multimetrem jego napięcie. 
* **Napięcie 7 V – 12 V:** Podłączasz pod złącze śrubowe **+12V**, a zworka **5V Enable musi być ZAŁOŻONA** (wbudowany stabilizator sam wygeneruje 5 V dla logiki).
* **Napięcie powyżej 12 V (maks. 35 V):** Podłączasz pod złącze **+12V**, ale **musisz ZDJĄĆ zworkę 5V Enable** (inaczej spalisz stabilizator na płytce) i podać zewnętrzne 5 V na złącze **+5V**.
* **Napięcie 5 V (lub poniżej 7 V):** Musisz **ZDJĄĆ zworkę 5V Enable** i podać 5 V na **oba złącza** (+12V dla silników oraz +5V dla logiki).

**WAŻNE 2 (Minimalne napięcie do jazdy):** Nie zaleca się zasilania silników napięciem 5 V–6 V. Układ L298N generuje spadek napięcia wynoszący od **1,8 V do nawet 4,9 V**, więc przy zasilaniu 5 V na silnik trafi realnie około **2,5 V – 3,2 V** i robot może nie ruszyć. Do jazdy najlepiej używać minimum **7,4 V (np. Li-Ion 2S) – 12 V**.

**WAŻNE 3 (Zasilanie ESP32 z modułu):** Przy zasilaniu z zakresu 7 V – 12 V i założonej zworce, z zacisku **+5V** można zasilić ESP32 (podłączając go do pinu **VIN** lub **5V** w ESP). W praktyce jest to jednak ryzykowne – wbudowany stabilizator 78M05 jest zbyt słaby na nagłe skoki prądu generowane przez Wi-Fi, Bluetooth czy ESP-NOW, co powoduje restarty mikrokontrolera. Znacznie bezpieczniej jest użyć osobnej przetwornicy step-down (5 V na pin VIN lub 3,3 V na pin 3V3) albo chociaż dolutować kondensator **470 µF – 1000 µF** na linii 5 V.

| Zasilanie      | L298N           | Tłumaczenie                                                                          |
|----------------|-----------------|--------------------------------------------------------------------------------------|
| Czerwony kabel | Zacisk +5V/+12V | Jak wyżej wspomniałem, zależy od napięcia                                            |
| Czarny kabel   | Zacisk GND      | Ten Sam do którego podłączaliśmy mase z ESP, <br>masy zawsze muszą być współdzielone |

## Podłączenie silników

**WAŻNE:** Musi to tak być podłączone bo jak się pomyli kolejność to jeden jedzie w przód a drugi w tył XD

**Kanał A**
| Silnik         | L298N       |
|----------------|-------------|
| Czerwony kabel | Zacisk OUT1 |
| Czarny kabel   | Zacisk OUT2 |

**Kanał B**
| Silnik         | L298N       |
|----------------|-------------|
| Czerwony kabel | Zacisk OUT3 |
| Czarny kabel   | Zacisk OUT4 |
