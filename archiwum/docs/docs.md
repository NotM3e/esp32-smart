# Dokumentacja projektu: system smart home oparty na ESP32

> **Status:** specyfikacja projektu szkolnego
> **Zakres:** założenia, wymagania v1, architektura, kwestie otwarte
> **Powiązane:** [pinout](pinout.md) · [strona WWW](web-ui.md) · [komunikacja](communication.md) · [API](api.md) · [błędy](errors.md) · [ustawienia](settings.md) · [bezpieczeństwo](security.md) · [decyzje](decisions.md)

## 1. Cel projektu

System smart home na ESP32. Użytkownik ma sterować urządzeniami oraz przeglądać informacje o warunkach w pomieszczeniu i pogodzie na zewnątrz.

Automatyzacje są możliwe w przyszłości, ale **pierwsza wersja ich nie zawiera**. Skupia się na działającej kontroli żarówki, połączeniu z siecią Wi‑Fi i prostej stronie internetowej.

## 2. Zakres funkcjonalny

### Pierwsza wersja (wymagane)

- Połączenie ESP z siecią Wi‑Fi (dane w `secrets.h`, patrz [security](security.md)).
- Strona internetowa dostępna w tej samej sieci lokalnej, chroniona hasłem.
- Podstawowa kontrola jednej smart żarówki.
- Prosty ekran OLED pełniący funkcję podglądu, bez menu. Pokazuje adres IP strony.
- Komunikaty o błędach (np. utrata Wi‑Fi, niedostępność żarówki) na ekranie i na stronie, według wspólnej tabeli kodów ([errors](errors.md)).
- Zachowanie ustawień po restarcie (`Preferences`, patrz [settings](settings.md)).
- Szczegółowe ustawienia dostępne przez stronę internetową.

### Funkcje planowane na później

- Kontrola smart gniazdek.
- Odczyt temperatury, wilgotności i ciśnienia w pomieszczeniu.
- Pogoda na zewnątrz z internetowego źródła, wybór lokalizacji.
- Menu na ekranie i konfigurowalne przyciski.
- Automatyzacje i harmonogramy.
- Odczyt danych po zdarzeniu lub co określony czas.

### Etapy

- **Etap 1 (obecny):** komunikacja płytka ↔ użytkownik: Wi‑Fi, ekran, strona, logowanie, WebSocket, ustawienia, błędy. Żarówka jest **symulowana** (`MockBulb`).
- **Etap 2:** prawdziwa żarówka po wyborze modelu ([decisions.md](decisions.md), O‑01).

## 3. Architektura

### ESP zarządca

- połączenie z Wi‑Fi;
- serwowanie strony (pliki z LittleFS) i API w sieci lokalnej;
- sterowanie żarówką (przez warstwę abstrakcji, patrz [communication](communication.md));
- wyświetlanie podstawowych informacji na ekranie;
- sygnalizowanie błędów.

### ESP pogodynka (koncepcja do potwierdzenia)

Docelowo pomiary w pomieszczeniu oraz pobieranie pogody z internetu. W v1 nie jest wymagana. Nie ustalono, czy będzie osobnym urządzeniem, czy czujniki trafią do ESP zarządcy.

### Sieć i dostęp

- **Urządzenie pracuje w sieci szkolnej dostępnej dla uczniów**, a nie w sieci domowej.
- Strona jest dostępna tylko lokalnie. ESP nie jest wystawiane do internetu (brak port forwardingu, brak chmury).
- Ponieważ do sieci mają dostęp inne osoby, dostęp do strony wymaga hasła i obowiązują wymagania z [security.md](security.md).
- Szczegóły do sprawdzenia: client isolation, WPA2‑Enterprise, pasmo 2,4 GHz ([decisions.md](decisions.md)).
- Użytkownik znajduje stronę po **adresie IP wyświetlanym na ekranie** (`http://<IP>`).

## 4. Sprzęt

### Płytka ESP

Szczegóły układu i wyprowadzeń: [pinout.md](pinout.md). ESP32 to mikrokontroler, a CH340 to osobny układ USB–UART na płytce deweloperskiej, służący do komunikacji z komputerem.

### Ekran

- OLED 128×64, I²C (SDA GPIO21, SCL GPIO22), biblioteka U8g2, kontroler SSD1306 (założony, niepotwierdzony).
- W v1 tylko podgląd, bez menu.
- **Zawartość ekranu v1 (propozycja):**
  1. nazwa urządzenia;
  2. stan Wi‑Fi i adres IP (`http://192.168.x.x`);
  3. stan żarówki (wł./wył., niedostępna);
  4. najważniejszy aktywny błąd (kod i krótki opis) albo „OK".
- Podczas łączenia z Wi‑Fi ekran pokazuje „Łączenie z Wi‑Fi…". Przy utracie Wi‑Fi tylko ekran może to pokazać na żywo, bo strona jest wtedy niedostępna.

### Przyciski

**Poza v1.** Planowane dwa przyciski (próg krótkie/długie: **1000 ms**, debounce ok. 30 ms, `INPUT_PULLUP`), a restart przez przytrzymanie obu zostanie zaprojektowany później (czas przytrzymania do ustalenia, [decisions.md](decisions.md) O‑07).

### Sensory

- Docelowo: temperatura, wilgotność, ciśnienie w pomieszczeniu.
- Modele nie zostały wybrane. Przed zakupem sprawdzić zgodność z ESP32 (3,3 V), interfejs, zakres pomiaru i dokumentację, a nie kierować się wyłącznie ceną.

## 5. Smart żarówki i gniazdka

Model żarówki i sposób komunikacji **nie zostały wybrane**. To główna otwarta decyzja projektu. Przed zakupem ustalić:

1. Protokół: Wi‑Fi, Zigbee, Bluetooth, Matter czy inny?
2. Czy wymaga bramki producenta?
3. Czy da się sterować lokalnie, bez konta i chmury?
4. Czy ma udokumentowane API lub działa z wybraną platformą?
5. Czy potrzebne jest tylko włączanie i wyłączanie, czy też jasność, kolor i temperatura barwowa?
6. **Nowe:** czy żarówka będzie w tej samej sieci co ESP i czy sieć szkolna pozwala na komunikację między urządzeniami (client isolation)?

W v1 wybieramy **jeden konkretny model** i testujemy sterowanie przed integracją z ESP. API strony nie zależy od modelu: obsługiwane funkcje są opisane polem `capabilities` ([api.md](api.md)).

W etapie 1 sterownikiem jest symulator `MockBulb` (patrz [communication.md](communication.md) §3). Pytania powyżej dotyczą etapu 2.

## 6. Strona internetowa

Szczegóły: [web-ui.md](web-ui.md), [communication.md](communication.md), [api.md](api.md).

Ustalone:

- pliki strony w LittleFS, dane przez API JSON;
- aktualizacje na żywo przez WebSocket;
- logowanie formularzem z sesją (cookie);
- wyświetlanie danych systemu i konfiguracja ustawień ze strony.

## 7. Pogoda i pomiary

Dwa rodzaje danych:

- **warunki w pomieszczeniu**: lokalne sensory;
- **pogoda na zewnątrz**: zewnętrzne źródło przez internet.

Źródło, lokalizacja i częstotliwość pobierania nie są wybrane (funkcja po v1). Uwaga: sieć szkolna może filtrować ruch wychodzący, co trzeba będzie sprawdzić przed wdrożeniem pogody.

## 8. Konfiguracja i przechowywanie ustawień

- Ustawienia są przechowywane lokalnie w `Preferences` (NVS) i zachowują się po restarcie. Zewnętrzny serwer nie jest potrzebny.
- Strona służy do przeglądania i zmiany ustawień, a zapis wykonuje ESP.
- Dane **nie są szyfrowane** (decyzja projektowa, patrz [security.md](security.md)).
- Lista kluczy, typy, wartości domyślne i zachowanie przy resecie: [settings.md](settings.md).

## 9. Obsługa błędów

Błędy są raportowane na ekranie i na stronie, ze wspólnym kodem (np. `WIFI_LOST`, `BULB_UNREACHABLE`, `CONFIG_SAVE_FAIL`). Pełna tabela i zasady prezentacji: [errors.md](errors.md).

## 10. Założenia i ograniczenia

- Projekt szkolny, pierwsza wersja możliwie prosta.
- Automatyzacje poza v1.
- Urządzenia (żarówka, gniazdka, czujniki, źródło pogody) niewybrane.
- Dostęp tylko w sieci lokalnej (szkolnej), bez TLS (świadome ograniczenie).
- Rejestr decyzji i pytań otwartych: [decisions.md](decisions.md).
