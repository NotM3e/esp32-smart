Układ **ESP32-D0WD-V3** (obudowa QFN48, 5×5 mm) posiada **48 wyprowadzeń fizycznych** (plus pad termiczny GND) oraz **34 programowalne piny GPIO** pracujące z logiką **3,3 V** (zakres zasilania: 2,3 V – 3,6 V).

```
Mikrokontroler:    Espressif ESP32-D0WD-V3, revision v3.1
CPU:               Xtensa LX6, 2 rdzenie, do 240 MHz
Łączność:          Wi‑Fi 2,4 GHz, Bluetooth
Kwarc:             40 MHz
Konwerter USB–UART: QinHeng Electronics CH340

Wyświetlacz:       OLED, 128 × 64 px — według sterownika zadeklarowanego w kodzie
Kontroler ekranu:  SSD1306 — założony przez kod, niepotwierdzony samym działaniem
Interfejs ekranu:  I²C
Piny I²C:          SDA GPIO21, SCL GPIO22
Kolory:            monochromatyczny według deklaracji SSD1306; możliwy stały odcień
                   światła lub dwubarwne fragmenty panelu, ale nie programowalne kolory
Biblioteka:        U8g2
```

---

## Podsumowanie kategorii wyprowadzeń

- **Zasilanie i masa (GND):** Piny 1, 3, 4, 19, 37, 43 oraz 46 odpowiadają za zasilanie 3,3 V (część analogowa, logika, CPU, RTC). Pin 26 zasila interfejs SDIO (`VDD_SDIO` – 1,8 V lub 3,3 V), a centralny pad pod układem (49) to masa (`GND`).
- **RF i rezonator kwarcowy:** Pin 2 to wejście antenowe (`LNA_IN`); piny 44–45 służą do podłączenia zewnętrznego rezonatora kwarcowego 40 MHz; piny 47–48 (`CAP1`/`CAP2`) obsługują wewnętrzne strojenie analogowe/RF.
- **JTAG i UART:** Piny 17, 18, 20, 21 obsługują debugowanie sprzętowe JTAG; piny 40–41 pełnią funkcję głównego portu UART0 (RX/TX) do programowania i logów rozruchowych.

---

## Pełna tabela wyprowadzeń (QFN48)

| Nr pinu | Nazwa pinu | Typ | Główne funkcje i opis |
| --- | --- | --- | --- |
| **1** | `VDDA` | Zasilanie | Zasilanie analogowe (3,3 V) |
| **2** | `LNA_IN` | I/O | Wejście/wyjście RF (antena Wi-Fi / Bluetooth) |
| **3** | `VDD3P3` | Zasilanie | Zasilanie wzmacniacza RF (3,3 V) |
| **4** | `VDD3P3` | Zasilanie | Zasilanie wzmacniacza RF (3,3 V) |
| **5** | `SENSOR_VP` | Wejście | **GPIO36**, ADC1_CH0, RTC_GPIO0 *(tylko wejście)* |
| **6** | `SENSOR_CAPP` | Wejście | **GPIO37**, ADC1_CH1, RTC_GPIO1 *(tylko wejście)* |
| **7** | `SENSOR_CAPN` | Wejście | **GPIO38**, ADC1_CH2, RTC_GPIO2 *(tylko wejście)* |
| **8** | `SENSOR_VN` | Wejście | **GPIO39**, ADC1_CH3, RTC_GPIO3 *(tylko wejście)* |
| **9** | `CHIP_PU` | Wejście | Reset / Enable układu (stan wysoki = włączony) |
| **10** | `VDET_1` | Wejście | **GPIO34**, ADC1_CH6, RTC_GPIO4 *(tylko wejście)* |
| **11** | `VDET_2` | Wejście | **GPIO35**, ADC1_CH7, RTC_GPIO5 *(tylko wejście)* |
| **12** | `32K_XP` | I/O | **GPIO32**, ADC1_CH4, TOUCH9, RTC_GPIO9, kwarc 32 kHz |
| **13** | `32K_XN` | I/O | **GPIO33**, ADC1_CH5, TOUCH8, RTC_GPIO8, kwarc 32 kHz |
| **14** | `GPIO25` | I/O | **GPIO25**, DAC_1, ADC2_CH8, RTC_GPIO6 |
| **15** | `GPIO26` | I/O | **GPIO26**, DAC_2, ADC2_CH9, RTC_GPIO7 |
| **16** | `GPIO27` | I/O | **GPIO27**, ADC2_CH7, TOUCH7, RTC_GPIO17 |
| **17** | `MTMS` | I/O | **GPIO14**, ADC2_CH6, TOUCH6, RTC_GPIO16, JTAG TMS |
| **18** | `MTDI` | I/O | **GPIO12**, ADC2_CH5, TOUCH5, RTC_GPIO15, JTAG TDI *(Strapping)* |
| **19** | `VDD3P3_RTC` | Zasilanie | Zasilanie domeny RTC oraz części GPIO (3,3 V) |
| **20** | `MTCK` | I/O | **GPIO13**, ADC2_CH4, TOUCH4, RTC_GPIO14, JTAG TCK |
| **21** | `MTDO` | I/O | **GPIO15**, ADC2_CH3, TOUCH3, RTC_GPIO13, JTAG TDO *(Strapping)* |
| **22** | `GPIO2` | I/O | **GPIO2**, ADC2_CH2, TOUCH2, RTC_GPIO12 *(Strapping)* |
| **23** | `GPIO0` | I/O | **GPIO0**, ADC2_CH1, TOUCH1, RTC_GPIO11 *(Strapping – tryb boot)* |
| **24** | `GPIO4` | I/O | **GPIO4**, ADC2_CH0, TOUCH0, RTC_GPIO10 |
| **25** | `GPIO16` | I/O | **GPIO16**, U2RXD (UART2 RX) |
| **26** | `VDD_SDIO` | Zasilanie | Zasilanie zewnętrznej pamięci Flash/PSRAM (1,8 V lub 3,3 V) |
| **27** | `GPIO17` | I/O | **GPIO17**, U2TXD (UART2 TX) |
| **28** | `SD_DATA_2` | I/O | **GPIO9**, SPIHD *(zwykle zajęty przez pamięć Flash)* |
| **29** | `SD_DATA_3` | I/O | **GPIO10**, SPIWP *(zwykle zajęty przez pamięć Flash)* |
| **30** | `SD_CMD` | I/O | **GPIO11**, SPICS0 *(zwykle zajęty przez pamięć Flash)* |
| **31** | `SD_CLK` | I/O | **GPIO6**, SPICLK *(zwykle zajęty przez pamięć Flash)* |
| **32** | `SD_DATA_0` | I/O | **GPIO7**, SPIQ *(zwykle zajęty przez pamięć Flash)* |
| **33** | `SD_DATA_1` | I/O | **GPIO8**, SPID *(zwykle zajęty przez pamięć Flash)* |
| **34** | `GPIO5` | I/O | **GPIO5**, VSPICS0 *(Strapping)* |
| **35** | `GPIO18` | I/O | **GPIO18**, VSPICLK |
| **36** | `GPIO23` | I/O | **GPIO23**, VSPID |
| **37** | `VDD3P3_CPU` | Zasilanie | Zasilanie rdzeni CPU oraz szybkich peryferiów (3,3 V) |
| **38** | `GPIO19` | I/O | **GPIO19**, VSPIQ |
| **39** | `GPIO22` | I/O | **GPIO22**, domyślny I2C SCL |
| **40** | `U0RXD` | I/O | **GPIO3**, UART0 RX (programowanie / konsola) |
| **41** | `U0TXD` | I/O | **GPIO1**, UART0 TX (programowanie / konsola) |
| **42** | `GPIO21` | I/O | **GPIO21**, domyślny I2C SDA |
| **43** | `VDDA` | Zasilanie | Zasilanie analogowe (3,3 V) |
| **44** | `XTAL_N` | Wejście | Wyprowadzenie rezonatora kwarcowego 40 MHz |
| **45** | `XTAL_P` | Wyjście | Wyprowadzenie rezonatora kwarcowego 40 MHz |
| **46** | `VDDA` | Zasilanie | Zasilanie analogowe (3,3 V) |
| **47** | `CAP2` | Analog | Zewnętrzny kondensator filtrujący obwodu RF |
| **48** | `CAP1` | Analog | Zewnętrzny kondensator filtrujący obwodu RF |
| **49** | `GND` | Masa | Centralny pad termiczny pod układem (masa) |

---

## Kluczowe zasady projektowe i programistyczne

- **Piny wyłącznie wejściowe (Input-Only):** **GPIO34, GPIO35, GPIO36, GPIO37, GPIO38 oraz GPIO39** nie posiadają buforów wyjściowych ani wewnętrznych rezystorów podciągających/ściągających (`pull-up`/`pull-down`). Mogą służyć wyłącznie jako wejścia cyfrowe lub kanały przetwornika **ADC1**.
- **Piny pamięci Flash (SPI):** Piny od **GPIO6 do GPIO11** (`SD_CLK`, `SD_DATA_0–3`, `SD_CMD`) są standardowo podłączone do zewnętrznej pamięci SPI Flash i nie należy ich używać w projektach jako zwykłych pinów GPIO.
- **Piny konfiguracyjne (Strapping Pins):** **GPIO0, GPIO2, GPIO5, GPIO12 oraz GPIO15** decydują o trybie uruchamiania układu oraz napięciu pamięci Flash podczas resetu.
    - **GPIO12** musi być w stanie niskim (`LOW`) podczas startu dla pamięci Flash 3,3 V.
    - **GPIO0** w stanie wysokim (`HIGH`) uruchamia normalny program, a zwarcie go do masy (`LOW`) podczas resetu wprowadza układ w tryb wgrywania oprogramowania (Bootloader).
- **Konflikt ADC2 i Wi-Fi:** Przetwornik **ADC2** (`GPIO0, 2, 4, 12, 13, 14, 15, 25, 26, 27`) jest współdzielony ze sterownikiem Wi-Fi. Gdy moduł Wi-Fi jest aktywny, odczyty z kanałów ADC2 są niemożliwe — do pomiarów analogowych używaj wtedy wyłącznie **ADC1** (`GPIO32–39`).

---

## Przypisanie pinów w projekcie

| Funkcja | GPIO | Uwagi |
|---|---|---|
| OLED SDA (I²C) | 21 | Domyślny SDA |
| OLED SCL (I²C) | 22 | Domyślny SCL |
| Przycisk 1 | *(nieprzypisany)* | Propozycja: GPIO32 |
| Przycisk 2 | *(nieprzypisany)* | Propozycja: GPIO33 |

Przyciski podłączamy między pin a GND i używamy `INPUT_PULLUP`. GPIO32 i GPIO33 mają wewnętrzny pull‑up, nie są pinami strapping ani Flash, a przyciski nie korzystają z ADC, więc konflikt ADC2/Wi‑Fi ich nie dotyczy.

**Pinów do uniknięcia w projekcie:** GPIO6–11 (Flash), GPIO0, 2, 5, 12, 15 (strapping), GPIO34–39 (tylko wejście, bez pull‑up, więc nie nadają się na przyciski bez zewnętrznego rezystora).
