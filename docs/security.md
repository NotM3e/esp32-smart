# Bezpieczeństwo

## 1. Kontekst

ESP32 działa w **sieci szkolnej dostępnej dla uczniów**. Każdy w tej sieci może próbować otworzyć stronę, zgadywać hasło i podsłuchiwać ruch HTTP. Skupiamy się na rozsądnym poziomie dla projektu szkolnego, a ograniczenia, które świadomie akceptujemy, opisujemy w §4.

## 2. Wymagania

### Uwierzytelnianie i sesje

| ID | Wymaganie |
|---|---|
| SEC‑1 | Wszystkie `/api/*` i `/ws` wymagają ważnej sesji, poza `POST /api/auth/login`. |
| SEC‑2 | Token sesji: 128 bitów z `esp_random()` (zapis szesnastkowy). Wi‑Fi jest włączone, więc generator jest sprzętowy. |
| SEC‑3 | Ciasteczko: `HttpOnly; SameSite=Strict; Path=/`. Flaga `Secure` niemożliwa bez HTTPS. |
| SEC‑4 | Sesja wygasa po 30 min bezczynności (propozycja). Wylogowanie i zmiana hasła unieważniają sesje. |
| SEC‑5 | Maks. 4 równoczesne sesje (RAM). Przy nadmiarze usuwana jest najstarsza. |
| SEC‑6 | Brak stałego hasła „fabrycznego" w repo. Hasło początkowe pochodzi z `secrets.h`, a pierwsze logowanie wymusza jego zmianę. |
| SEC‑7 | Hasło: min. 8, maks. 64 znaki. |

### Ochrona przed zgadywaniem

| ID | Wymaganie |
|---|---|
| SEC‑8 | Po 5 nieudanych logowaniach z jednego adresu IP blokada na 60 s (propozycja). Śledzimy kilka ostatnich adresów (mała tablica). |
| SEC‑9 | Każda nieudana odpowiedź jest opóźniona o ok. 1 s. |
| SEC‑10 | Porównanie skrótów w stałym czasie. |

### Przechowywanie hasła

| ID | Wymaganie |
|---|---|
| SEC‑11 | Hasło przechowywane jako skrót z solą (np. SHA‑256 z `mbedtls`), nie tekstem jawnym. Opcjonalnie PBKDF2. |
| SEC‑12 | Hasła, tokeny i skróty nie trafiają do logów Serial, odpowiedzi API ani komunikatów błędów. |

### Aplikacja WWW

| ID | Wymaganie |
|---|---|
| SEC‑13 | Żądania zmieniające stan wymagają `Content-Type: application/json` (ochrona przed prostym CSRF obok `SameSite=Strict`). |
| SEC‑14 | Handshake WebSocket sprawdza sesję **i** nagłówek `Origin` (musi odpowiadać `Host`), co chroni przed przejęciem WS z cudzej strony. |
| SEC‑15 | UI wstawia dane od użytkownika (np. `dev_name`) przez `textContent`. Zakaz `innerHTML` (XSS). |
| SEC‑16 | Limity: ciało żądania 1 KB, wiadomość WS 512 B, maks. 4 klienty WS. |
| SEC‑17 | W v1 brak OTA, serwera telnet i innych dodatkowych usług sieciowych. |

### Sekrety i repozytorium

| ID | Wymaganie |
|---|---|
| SEC‑18 | `secrets.h` (Wi‑Fi, hasło początkowe) jest w `.gitignore`. W repo tylko `secrets.example.h`. |
| SEC‑19 | Jeśli `secrets.h` kiedykolwiek trafi do historii Gita, trzeba zmienić hasło do Wi‑Fi (usunięcie pliku nie wystarczy). |

## 3. Zagrożenia i ograniczenia

| Zagrożenie | Skutek | Ograniczenie |
|---|---|---|
| Zgadywanie hasła przez ucznia | Przejęcie sterowania żarówką | SEC‑6…10 |
| Podsłuch HTTP (sniffing) | Wyciek hasła lub tokenu sesji | **Brak** (przyjęte ryzyko, §4) |
| Przejęcie sesji | Sterowanie jak właściciel | Krótki czas sesji, `HttpOnly`, `SameSite`, zmiana hasła kasuje sesje |
| Przeciążenie ESP (wiele połączeń) | Utrata dostępności | Limity SEC‑5, SEC‑16 |
| Fizyczny dostęp do płytki | Odczyt flash (Wi‑Fi, skrót hasła) | **Brak** (przyjęte ryzyko, §4) |
| Cudza strona wysyłająca żądania do ESP | Nieautoryzowane polecenia | SEC‑3, 13, 14 |
| Wyciek `secrets.h` w repo | Dostęp do sieci szkolnej | SEC‑18, 19 |

## 4. Świadomie przyjęte ryzyka

1. **Brak HTTPS.** Ruch jest nieszyfrowany. Ktoś w tej samej sieci może przechwycić hasło lub sesję. TLS na ESP32 jest możliwy, ale dla v1 wykracza poza zakres. **Nie używaj tego hasła nigdzie indziej.**
2. **Brak szyfrowania `Preferences`/flash.** Osoba z fizycznym dostępem do płytki odczyta dane z pamięci. Dotyczy to też danych Wi‑Fi zapisanych w firmware.
3. **Jedno wspólne hasło** bez kont i ról. Każdy, kto je zna, ma pełny dostęp (sterowanie i konfiguracja).
4. Zamiast dostępu przez internet: ESP nie jest wystawiane na zewnątrz (brak przekierowań portów, brak chmury).

## 5. Uwagi organizacyjne

Przed wdrożeniem w sieci szkolnej warto uzgodnić z nauczycielem lub administratorem, że takie urządzenie może się w niej znaleźć, oraz sprawdzić ograniczenia sieci ([decisions.md](decisions.md)).
