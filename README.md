# Robot oparty na ESP32

## Potrzebne komponenty
- ESP32 (najlepiej klasyczne, np. NodeMCU-32)
- Sterownik silników L298N
- 2x silniki TT (żółte) + koła
- Zewnętrzne źródło zasilania: koszyk na baterie 8xAA (~12 V) *(koszyk 4xAA jest za słaby)*
- Przetwornica step-down **MP1584EN** (wyregulowana na **4,9 V – 5,0 V**)
- Złączki **WAGO** do rozprowadzenia zasilania (`+5V` i `GND`)
- Serwo **SG90**
- Moduł czytnika kart microSD (SPI) + karta sformatowana w **FAT32** z plikiem `/song.mp3`
- Wzmacniacz audio I2S **MAX98357A** + głośnik (np. 3 W)

---

## Zasilanie i rozprowadzenie szyn (WAGO)

W tym projekcie zasilanie silników (12 V) jest oddzielone od zasilania elektroniki (5 V), aby uniknąć restartów ESP32 przy ruszaniu i odtwarzaniu dźwięku.

1. **Linia 12 V (z koszyka 8xAA):**
   - Czerwony przewód (`+12V`) trafia bezpośrednio na zacisk **`+12V` w L298N** oraz na wejście **`IN+` przetwornicy MP1584EN**.
   - **WAŻNE:** Zworka **5V Enable** na płytce L298N musi być **ZDJĘTA** (logikę L298N zasilamy z przetwornicy, a nie z wbudowanego stabilizatora).
   - Można spiąc to wszystko Wago

2. **Szyna `+5V` (złączka WAGO podłączona do `OUT+` przetwornicy MP1584EN):**
   *Przed podłączeniem czegokolwiek wyreguluj przetwornicę multimetrem na **4,9 V – 5,0 V**.* Do tej szyny podłączasz:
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

## Podłączenie ESP32 do L298N

| L298N      | ESP32    | Opis                                                                               |
|------------|----------|------------------------------------------------------------------------------------|
| ENA        | GPIO 25  | Regulacja prędkości (PWM) dla Kanału A                                             |
| IN1        | GPIO 26  | Sterowanie kierunkiem obrotów Kanału A                                             |
| IN2        | GPIO 27  | Sterowanie kierunkiem obrotów Kanału A                                             |
| ENB        | GPIO 13  | Regulacja prędkości (PWM) dla Kanału B                                             |
| IN3        | GPIO 14  | Sterowanie kierunkiem obrotów Kanału B                                             |
| IN4        | GPIO 12  | Sterowanie kierunkiem obrotów Kanału B                                             |
| Zacisk GND | WAGO GND | Wspólna masa — niezbędna, aby sygnały sterujące z ESP32 były poprawnie odczytywane |

---

## Podłączenie silników

**WAŻNE:** Musi być podłączone dokładnie w tej kolejności, bo jak się pomyli kable, to jedno koło pojedzie w przód, a drugie w tył XD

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

## Podłączenie serwa SG90

| Przewód serwa              | Gdzie podłączyć | Opis                                   |
|----------------------------|-----------------|----------------------------------------|
| **Żółty** (ze strzałką)    | ESP32 `GPIO 32` | Sygnał PWM (osobny Timer 2 w kodzie)   |
| **Czerwony** (środkowy)    | WAGO `+5V`      | Zasilanie z przetwornicy MP1584EN      |
| **Brązowy**                | WAGO `GND`      | Wspólna masa                           |

---

## Podłączenie czytnika kart SD (SPI)

Karta pamięci musi być sformatowana jako **FAT32**, a plik dźwiękowy nazwany dokładnie `song.mp3` w głównym katalogu karty (albo trzeba będzie zmieniać w `Config.h`, a tego nie chcemy) (**Na razie jest makrena XD**).

| Pin na czytniku SD | Gdzie podłączyć | Opis                                               |
|--------------------|-----------------|----------------------------------------------------|
| **+5V**            | WAGO `+5V`      | Zasilanie modułu (używa wbudowanego stabilizatora) |
| **+3.3V**          | *Zostaw pusty*  | Nie podłączać jednocześnie z +5V                   |
| **GND**            | WAGO `GND`      | Wspólna masa (wystarczy jeden z dwóch pinów GND)   |
| **CS**             | ESP32 `GPIO 5`  | Chip Select                                        |
| **MOSI**           | ESP32 `GPIO 23` | Master Out Slave In                                |
| **SCK**            | ESP32 `GPIO 18` | Zegar SPI                                          |
| **MISO**           | ESP32 `GPIO 19` | Master In Slave Out                                |

---

## Podłączenie wzmacniacza MAX98357A (I2S) i głośnika

**UWAGA:** Nigdy nie zwieraj ze sobą przewodów głośnika (`+` i `-`) ani nie podłączaj żadnego z nich do masy `GND` — uszkodzi to wzmacniacz.

| Pin na MAX98357A | Gdzie podłączyć | Opis                                            |
|------------------|-----------------|-------------------------------------------------|
| **Vin**          | WAGO `+5V`      | Zasilanie wzmacniacza                           |
| **GND**          | WAGO `GND`      | Wspólna masa                                    |
| **BCLK**         | ESP32 `GPIO 21` | Zegar bitowy I2S                                |
| **LRC**          | ESP32 `GPIO 22` | Wybór kanału (LRCLK)                            |
| **DIN**          | ESP32 `GPIO 17` | Dane audio (często opisany jako `TX2`)          |
| **GAIN**         | *Zostaw pusty*  | Domyślne wzmocnienie 9 dB                       |
| **SD**           | *Zostaw pusty*  | Domyślnie aktywny (miksowanie L+R)              |
| **`+` / `-`**    | Głośnik         | Złącze śrubowe (czerwony do `+`, czarny do `-`) |

---

## Dodatkowe uwagi o zasilaniu L298N (ściągawka)
- **Minimalne napięcie do jazdy:** Układ L298N ma duży spadek napięcia (1,8 V – 4,9 V), więc przy zasilaniu 5 V–6 V silniki mogą nie mieć siły ruszyć. Najlepiej zasilać je napięciem **7,4 V – 12 V**.
- **Zworka 5V Enable:** Przy napięciu powyżej 12 V lub gdy zasilasz logikę z zewnętrznej przetwornicy (jak w tym projekcie), zworka **musi być zdjęta**. Zasilanie ESP32 z wbudowanego stabilizatora 78M05 w L298N jest ryzykowne ze względu na skoki prądu Wi-Fi/ESP-NOW (powoduje restarty), dlatego używamy zewnętrznej przetwornicy MP1584EN.