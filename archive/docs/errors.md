# Kody błędów

Jeden kod to jeden błąd, który występuje w kodzie, na ekranie, w API i w dokumentacji. Wszystkie komunikaty są po polsku.

## 1. Błędy stanu systemu

Trwają, dopóki przyczyna nie ustąpi. Są listowane w `errors[]` ([api.md](api.md)) i pokazywane na ekranie. Priorytet: 1 = najwyższy.

| Kod | Pr. | Kiedy powstaje | Kiedy znika | Ekran (≤ 21 znaków/linia) | Strona |
|---|---|---|---|---|---|
| `FS_MOUNT_FAIL` | 1 | Nie udało się zamontować LittleFS | Po restarcie z poprawnym FS | `Blad systemu plikow` | niedostępna (brak plików) |
| `WIFI_CONNECT_FAIL` | 2 | Brak połączenia z Wi‑Fi przy starcie (limit czasu, złe dane, brak sieci) | Połączono | `Brak polaczenia Wi-Fi` | niedostępna (brak sieci) |
| `WIFI_LOST` | 2 | Utrata Wi‑Fi po wcześniejszym połączeniu | Połączono ponownie | `Utracono Wi-Fi` | tylko ekran (po powrocie: informacja o przerwie) |
| `BULB_NOT_CONFIGURED` | 4 | Brak `bulb_ip` w ustawieniach | Ustawiono adres | `Skonfiguruj zarowke` | „Skonfiguruj żarówkę w ustawieniach" |
| `BULB_UNREACHABLE` | 3 | 3 kolejne nieudane odczyty/polecenia (brak odpowiedzi) | Udana komunikacja | `Zarowka niedostepna` | „Żarówka nie odpowiada" |
| `BULB_CMD_FAILED` | 3 | Żarówka dostępna, ale odrzuciła polecenie | Udane polecenie | `Blad polecenia` | „Żarówka odrzuciła polecenie" |
| `CONFIG_LOAD_FAIL` | 4 | Błąd odczytu `Preferences` lub niezgodna wersja; użyto wartości domyślnych | Po zapisie poprawnej konfiguracji | `Blad ustawien` | „Użyto ustawień domyślnych" |

Kody planowane (po v1): `SENSOR_READ_FAIL`, `WEATHER_FETCH_FAIL`.

## 2. Błędy pojedynczych żądań

Pojawiają się tylko w odpowiedzi na konkretne żądanie. Nie trafiają do `errors[]`.

| Kod | HTTP / WS | Znaczenie |
|---|---|---|
| `AUTH_REQUIRED` | 401 / zamknięcie 4401 | Brak sesji |
| `SESSION_EXPIRED` | 401 / zamknięcie 4401 | Sesja wygasła lub unieważniona |
| `AUTH_INVALID_PASSWORD` | 401 | Złe hasło |
| `AUTH_TOO_MANY_ATTEMPTS` | 429 | Zablokowane logowanie (`retry_after_s`) |
| `CONFIG_INVALID` | 400 | Walidacja ustawień nieudana (`fields`) |
| `CONFIG_SAVE_FAIL` | 500 | Zapis do `Preferences` nie powiódł się |
| `BAD_REQUEST` | 400 / `nack` | Nieprawidłowa składnia lub nieobsługiwane pole |
| `TOO_MANY_CLIENTS` | 503 / zamknięcie 4429 | Limit połączeń WS |
| `INTERNAL_ERROR` | 500 | Nieoczekiwany błąd |

`BULB_UNREACHABLE` i `BULB_CMD_FAILED` mogą wystąpić w obu rolach: jako błąd stanu oraz jako powód `nack`.

## 3. Błąd tylko po stronie przeglądarki

| Kod | Znaczenie |
|---|---|
| `WS_DISCONNECTED` | Przeglądarka utraciła połączenie z ESP (nie ma go po stronie ESP) |

## 4. Zasady prezentacji

- **Ekran:** pokazuje jeden błąd, ten o najwyższym priorytecie (najniższa liczba). Przy równym priorytecie pokazywany jest najnowszy. Format: linia z kodem lub skrótem, linia z opisem. Brak błędów: „OK".
- **Strona:** baner z **wszystkimi** aktywnymi błędami, posortowanymi po priorytecie. Komunikaty pochodzą z mapy kod → tekst w `common.js` (źródłem prawdy jest ta tabela).
- **Wi‑Fi:** `WIFI_CONNECT_FAIL` i `WIFI_LOST` w czasie trwania nie mogą być pokazane na stronie (brak łączności). Strona widzi tylko `WS_DISCONNECTED`.
- Treści komunikatów nie mogą zawierać haseł, tokenów ani innych danych wrażliwych.
