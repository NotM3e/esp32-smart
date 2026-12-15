# Ustawienia i przechowywanie danych

## 1. Zasady

- Przechowywanie: `Preferences` (NVS), przestrzeń nazw **`smarthome`**.
- Klucze mają maks. **15 znaków** (ograniczenie NVS).
- Dane nie są szyfrowane (patrz [security.md](security.md)).
- Zapis tylko przy zmianie przez użytkownika. Nigdy cyklicznie (zużycie flash).
- Po każdym zapisie sprawdzamy wynik (`putX` zwraca liczbę zapisanych bajtów; 0 oznacza błąd → `CONFIG_SAVE_FAIL`).
- Stan żarówki **nie jest** zapisywany: pamięta go sama żarówka.

## 2. Ustawienia w `Preferences`

| Klucz | Typ | Domyślna | Zakres / walidacja | Edytowalne przez WWW | Opis |
|---|---|---|---|---|---|
| `cfg_ver` | UChar | 1 | — | nie | Wersja schematu (do przyszłych migracji) |
| `dev_name` | String | `Smart Home` | 1–32 znaki, bez znaków sterujących | tak | Nazwa urządzenia (strona i ekran) |
| `bulb_ip` | String | `""` | pusty lub poprawny IPv4 | tak | Adres żarówki (zależy od modelu, patrz [decisions.md](decisions.md)) |
| `bulb_poll_s` | UShort | 5 | 2–60 | tak | Co ile sekund ESP odpytuje żarówkę |
| `disp_contrast` | UChar | 128 | 0–255 | tak | Kontrast OLED |
| `disp_timeout_s` | UShort | 0 | 0–3600 (0 = nie wygaszaj) | tak | Wygaszanie ekranu po bezczynności |
| `pw_hash` | Bytes (32) | z hasła początkowego | — | tylko przez zmianę hasła | Skrót hasła panelu |
| `pw_salt` | Bytes (16) | losowa | — | nie | Sól do skrótu |
| `pw_changed` | Bool | false | — | nie | Czy użytkownik zmienił hasło początkowe (`false` oznacza `must_change_password`) |

Dalsze klucze (gniazdka, lokalizacja pogody, progi przycisków) zostaną dodane razem z funkcjami.

**Uwagi o ekranie:** wygaszanie ma sens (wypalanie OLED), ale błąd aktywny nie powinien być ukrywany. Ekran budzi się przy zmianie błędu. Do potwierdzenia na etapie implementacji.

## 3. Dane spoza `Preferences`

| Dane | Gdzie | Dlaczego |
|---|---|---|
| SSID i hasło Wi‑Fi | `secrets.h` (kompilacja) | Decyzja A5‑a; plik poza repo |
| Hasło początkowe panelu | `secrets.h` (kompilacja) | Używane przy pierwszym uruchomieniu i po resecie |

Zmiana danych Wi‑Fi wymaga ponownej kompilacji i wgrania firmware.

## 4. Zachowanie w sytuacjach szczególnych

**Pierwsze uruchomienie** (brak `cfg_ver`):

1. Zapisujemy wartości domyślne.
2. Losujemy sól i liczymy skrót hasła początkowego z `secrets.h`.
3. `pw_changed = false`, więc po pierwszym logowaniu panel wymusza zmianę hasła.

**Zmiana hasła:**

- Weryfikacja obecnego hasła, minimalna długość nowego (8 znaków, maks. 64).
- Zapis nowej soli i skrótu, `pw_changed = true`.
- Wszystkie sesje są unieważnione, a użytkownik loguje się ponownie.

**Przywrócenie ustawień** (`POST /api/system/reset-settings`):

- Czyszczone jest całe `smarthome`, po czym zapisywane są domyślne (jak przy pierwszym uruchomieniu).
- Hasło wraca do początkowego z `secrets.h`, `pw_changed = false`.
- Sesje unieważnione. Dane Wi‑Fi nie są ruszane, bo są w firmware.
- Wymaga zalogowania i potwierdzenia (`confirm: true` plus okno w UI).
- Utrata zasilania w trakcie resetu: przy starcie, jeśli brakuje `cfg_ver` lub kluczy, wykonywane jest ponowne ustawienie wartości domyślnych.

**Błąd odczytu / zapisu:**

- Odczyt: użyj wartości domyślnych i ustaw `CONFIG_LOAD_FAIL`.
- Zapis: nie potwierdzaj zmiany użytkownikowi, zwróć `CONFIG_SAVE_FAIL`, a poprzednie wartości zostają w użyciu.

## 5. Skutki zmian w trakcie pracy

| Ustawienie | Kiedy działa |
|---|---|
| `dev_name`, `disp_*` | Od razu |
| `bulb_ip`, `bulb_poll_s` | Od razu (restart sterownika żarówki) |
| hasło | Od razu, z wylogowaniem |
