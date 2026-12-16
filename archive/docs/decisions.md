# Decyzje i sprawy otwarte

## 1. Podjęte decyzje

| ID | Obszar | Decyzja | Uzasadnienie |
|---|---|---|---|
| D‑01 | Serwowanie strony | Pliki statyczne w LittleFS + API JSON (A1‑b) | Czytelny podział frontend/backend |
| D‑02 | Wymiana danych | WebSocket (A2‑c) + REST dla auth i konfiguracji | Aktualizacje na żywo, błędy natychmiast |
| D‑03 | Znajdowanie strony | Adres IP na ekranie (A3‑c) | Niezawodne w sieci szkolnej; mDNS opcjonalnie później |
| D‑04 | Logowanie | Formularz + sesja z ciasteczkiem (A4‑b) | Lepszy UX niż Basic Auth |
| D‑05 | Konfiguracja Wi‑Fi | Dane w kodzie (A5‑a), w `secrets.h` poza repo | Prostota, bez wycieku do Gita |
| D‑06 | Błędy | Wspólne kody na ekranie i stronie (A6‑c) | Jedna tabela, spójność |
| D‑07 | Forma dokumentacji | Markdown w repo, bez diagramów | Spójne z kodem |
| D‑08 | Przyciski | Próg krótkie/długie = 1 s | Usunięcie niespójności (przyciski poza v1) |
| D‑09 | Duplikaty w specyfikacji | Usunięte | — |
| D‑10 | Szyfrowanie danych | Brak szyfrowania `Preferences` ani flash | Decyzja projektowa, patrz [security.md](security.md) |
| D‑11 | Środowisko sieciowe | Sieć szkolna (WPA2) dostępna dla uczniów | Wymagania z [security.md](security.md) |
| D‑12 | Zmiana konfiguracji | `PATCH` zamiast `PUT` | Wysyłanie tylko zmienionych pól |
| D‑13 | Hasło panelu | Stała w `secrets.h`, bez zmiany z poziomu strony, bez wymuszania zmiany | Prostota; zapomniane hasło = zmiana w kodzie i ponowne wgranie |
| D‑14 | Żarówka w etapie 1 | Symulator `MockBulb` za interfejsem sterownika | Brak żarówki; testowanie komunikacji niezależnie od sprzętu |
| D‑15 | Przyciski | Poza v1; restart obu przycisków po v1 | Nie są potrzebne do komunikacji płytka ↔ użytkownik |

## 2. Sprawy otwarte

| ID | Sprawa | Wpływ | Propozycja |
|---|---|---|---|
| O‑01 | Model żarówki i protokół | Prawdziwy sterownik, `bulb_ip`, `capabilities` | Nie blokuje etapu 1; wybrać przed etapem 2 |
| O‑02 | **Client isolation w sieci szkolnej** (WPA2 potwierdzone) | Czy telefon w ogóle dotrze do ESP | Test: ESP z IP na ekranie, otwarcie strony z telefonu w tym samym Wi‑Fi. Plan B: własny router lub hotspot |
| O‑03 | Rezerwacja IP w sieci szkolnej | Stałość adresu na ekranie | Poprosić o rezerwację DHCP, jeśli możliwe |
| O‑04 | Środowisko budowania (Arduino IDE / PlatformIO) | Instrukcja wgrywania LittleFS | PlatformIO ułatwia wgranie systemu plików |
| O‑05 | Biblioteka serwera | WS wymaga serwera asynchronicznego | `ESPAsyncWebServer` + `AsyncTCP`, `ArduinoJson`; sprawdzić aktualny stan bibliotek przed startem |
| O‑06 | Parametry limitów (sesja 30 min, 5 prób/60 s, 4 klienty) | Użyteczność vs bezpieczeństwo | Wartości startowe, do przetestowania |
| O‑07 | Restart dwoma przyciskami (czas przytrzymania) | Funkcja po v1 | Wrócić do tematu przy obsłudze przycisków |
| O‑08 | Źródło pogody, czujniki, gniazdka | Funkcje po v1 | Po v1 |

Zamknięte: hasło początkowe i wymuszanie zmiany (D‑13), skrót hasła (D‑13).

## 3. Etapy prac

**Etap 1: komunikacja płytka ↔ użytkownik (symulowana żarówka)**

1. Szkielet firmware: Wi‑Fi, ekran z IP, LittleFS, serwer.
2. **Test sieci (O‑02):** otwarcie strony powitalnej z telefonu.
3. Logowanie i sesje.
4. Panel, WebSocket, sterowanie `MockBulb`.
5. Ustawienia (`Preferences`) i obsługa błędów (w tym symulowana awaria żarówki).
6. Testy i uzupełnienie dokumentacji.

**Etap 2: prawdziwa żarówka** (po O‑01): wybór modelu, test sterowania poza ESP, sterownik zastępujący `MockBulb`.

**Później:** przyciski, gniazdka, czujniki, pogoda, automatyzacje.
