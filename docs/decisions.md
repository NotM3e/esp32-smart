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
| D‑08 | Przyciski | Próg krótkie/długie = 1 s | Usunięcie niespójności |
| D‑09 | Duplikaty w specyfikacji | Usunięte | — |
| D‑10 | Szyfrowanie danych | Brak szyfrowania `Preferences` | Decyzja projektowa, patrz [security.md](security.md) |
| D‑11 | Środowisko sieciowe | Sieć szkolna dostępna dla uczniów | Wprowadza wymagania z [security.md](security.md) |
| D‑12 | Metoda zmiany konfiguracji | `PATCH` zamiast `PUT` | Wysyłanie tylko zmienionych pól |

## 2. Sprawy otwarte

| ID | Sprawa | Wpływ | Propozycja |
|---|---|---|---|
| O‑01 | **Model żarówki i protokół** | Sterownik żarówki, `bulb_ip`, `capabilities` | Wybrać jeden model, przetestować sterowanie poza ESP |
| O‑02 | **Czy sieć szkolna pozwala na projekt** (client isolation, WPA2‑Enterprise, 2,4 GHz, captive portal) | Czy całość w ogóle zadziała | Zapytać nauczyciela/administratora; plan B: własny router lub hotspot |
| O‑03 | Rezerwacja IP w sieci szkolnej | Stałość adresu na ekranie | Poprosić o rezerwację DHCP, jeśli możliwe |
| O‑04 | Hasło początkowe z `secrets.h` i wymuszenie zmiany | Sposób startu panelu | Zaakceptować lub wybrać inny mechanizm (np. kod PIN na ekranie) |
| O‑05 | Skrót hasła zamiast tekstu jawnego | Ochrona przy odczycie flash | Zostawić (kilka linii kodu), mimo braku szyfrowania |
| O‑06 | Czas przytrzymania obu przycisków dla restartu | Ryzyko przypadkowego restartu | Min. 3 s |
| O‑07 | Środowisko budowania (Arduino IDE / PlatformIO) | Instrukcja wgrywania LittleFS | PlatformIO ułatwia wgranie systemu plików |
| O‑08 | Biblioteka serwera | WS wymaga serwera asynchronicznego | `ESPAsyncWebServer` (aktywnie utrzymywany fork) + `AsyncTCP`, `ArduinoJson`; sprawdzić aktualny stan bibliotek przed startem |
| O‑09 | Parametry limitów (sesja 30 min, 5 prób/60 s, 4 klienty) | Użyteczność vs bezpieczeństwo | Wartości startowe, do przetestowania |
| O‑10 | Źródło pogody, czujniki, gniazdka | Funkcje po v1 | Po v1 |

## 3. Kolejność prac (propozycja)

1. O‑02: sprawdzić sieć szkolną.
2. O‑01: wybrać i przetestować żarówkę.
3. Szkielet firmware: Wi‑Fi, ekran z IP, LittleFS, serwer.
4. Logowanie i sesje.
5. Panel, WebSocket, sterowanie żarówką.
6. Ustawienia (`Preferences`) i obsługa błędów.
7. Testy i uzupełnienie dokumentacji.
