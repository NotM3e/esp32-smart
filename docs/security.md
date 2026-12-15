# Bezpieczeństwo

## 1. Kontekst

ESP32 działa w **sieci szkolnej (WPA2) dostępnej dla uczniów**. Każdy w tej sieci może próbować otworzyć stronę, zgadywać hasło i podsłuchiwać ruch HTTP. Dążymy do rozsądnego poziomu dla projektu szkolnego, a ograniczenia, które świadomie akceptujemy, opisuje §4.

## 2. Wymagania

### Uwierzytelnianie i sesje

| ID | Wymaganie |
|---|---|
| SEC‑1 | Wszystkie `/api/*` i `/ws` wymagają ważnej sesji, poza `POST /api/auth/login`. |
| SEC‑2 | Token sesji: 128 bitów z `esp_random()` (zapis szesnastkowy). Przy włączonym Wi‑Fi generator jest sprzętowy. |
| SEC‑3 | Ciasteczko: `HttpOnly; SameSite=Strict; Path=/`. Flaga `Secure` niemożliwa bez HTTPS. |
| SEC‑4 | Sesja wygasa po 30 min bezczynności (propozycja). Wylogowanie unieważnia sesję. Sesje są w RAM, więc restart ESP kasuje wszystkie. |
| SEC‑5 | Maks. 4 równoczesne sesje (RAM). Przy nadmiarze usuwana jest najstarsza. |
| SEC‑6 | Hasło panelu to stała `PANEL_PASSWORD` w `secrets.h`. Zalecane min. 8 znaków i inne niż używane gdzie indziej. Zmiana = edycja kodu i ponowne wgranie. W repo nie ma żadnego hasła. |

### Ochrona przed zgadywaniem

| ID | Wymaganie |
|---|---|
| SEC‑7 | Po 5 nieudanych logowaniach z jednego adresu IP blokada na 60 s (propozycja). Śledzimy kilka ostatnich adresów (mała tablica). |
| SEC‑8 | Każda nieudana odpowiedź jest opóźniona o ok. 1 s. |
| SEC‑9 | Porównanie hasła w stałym czasie (bez wczesnego wyjścia z pętli). |
| SEC‑10 | Hasło i tokeny nie trafiają do logów Serial, odpowiedzi API ani komunikatów błędów. |

### Aplikacja WWW

| ID | Wymaganie |
|---|---|
| SEC‑11 | Żądania zmieniające stan wymagają `Content-Type: application/json` (obok `SameSite=Strict` chroni przed prostym CSRF). |
| SEC‑12 | Handshake WebSocket sprawdza sesję **i** nagłówek `Origin` (musi odpowiadać `Host`), co chroni przed przejęciem WS z cudzej strony. |
| SEC‑13 | UI wstawia dane od użytkownika (np. `dev_name`) przez `textContent`. Zakaz `innerHTML` (XSS). |
| SEC‑14 | Limity: ciało żądania 1 KB, wiadomość WS 512 B, maks. 4 klienty WS. |
| SEC‑15 | W v1 brak OTA, telnetu i innych dodatkowych usług sieciowych. |

### Sekrety i repozytorium

| ID | Wymaganie |
|---|---|
| SEC‑16 | `secrets.h` (Wi‑Fi, hasło panelu) jest w `.gitignore`. W repo tylko `secrets.example.h`. |
| SEC‑17 | Jeśli `secrets.h` kiedykolwiek trafi do historii Gita, trzeba zmienić hasło do Wi‑Fi i hasło panelu (usunięcie pliku nie wystarczy). |

## 3. Zagrożenia i ograniczenia

| Zagrożenie | Skutek | Ograniczenie |
|---|---|---|
| Zgadywanie hasła przez ucznia | Przejęcie sterowania | SEC‑6…9 |
| Podsłuch HTTP (sniffing) | Wyciek hasła lub tokenu sesji | **Brak** (przyjęte ryzyko, §4) |
| Przejęcie sesji | Sterowanie jak właściciel | Wygasanie sesji, `HttpOnly`, `SameSite` |
| Przeciążenie ESP (wiele połączeń) | Utrata dostępności | SEC‑5, SEC‑14 |
| Fizyczny dostęp do płytki | Odczyt flash (hasła Wi‑Fi i panelu) | **Brak** (przyjęte ryzyko, §4) |
| Cudza strona wysyłająca żądania do ESP | Nieautoryzowane polecenia | SEC‑3, 11, 12 |
| Wyciek `secrets.h` w repo | Dostęp do sieci szkolnej i panelu | SEC‑16, 17 |

## 4. Świadomie przyjęte ryzyka

1. **Brak HTTPS.** Ruch jest nieszyfrowany. Ktoś w tej samej sieci może przechwycić hasło lub sesję. **Nie używaj hasła panelu nigdzie indziej.**
2. **Hasło panelu jawnie w firmware** i brak szyfrowania `Preferences`/flash. Osoba z fizycznym dostępem do płytki odczyta hasła Wi‑Fi i panelu.
3. **Jedno wspólne hasło**, bez kont i ról. Każdy, kto je zna, ma pełny dostęp.
4. **Brak zmiany hasła z poziomu strony** (decyzja D‑13). Wyciek hasła wymaga przeprogramowania płytki.
5. ESP nie jest wystawiane na zewnątrz (brak przekierowań portów, brak chmury).

## 5. Uwagi organizacyjne

Przed wdrożeniem w sieci szkolnej warto uzgodnić z nauczycielem lub administratorem, że takie urządzenie może się w niej znaleźć, oraz sprawdzić ograniczenia sieci ([decisions.md](decisions.md), O‑02).
