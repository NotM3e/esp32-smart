# Ustawienia i przechowywanie danych

## 1. Zasady

- Przechowywanie: `Preferences` (NVS), przestrzeń nazw **`smarthome`**.
- Klucze mają maks. **15 znaków** (ograniczenie NVS).
- Dane nie są szyfrowane (patrz [security.md](security.md)).
- Zapis tylko przy zmianie przez użytkownika, nigdy cyklicznie (zużycie flash).
- Po każdym zapisie sprawdzamy wynik (`putX` zwraca liczbę zapisanych bajtów; 0 oznacza błąd → `CONFIG_SAVE_FAIL`).
- Stan żarówki **nie jest** zapisywany: pamięta go sama żarówka (w trybie symulacji stan żyje w RAM i po restarcie wraca do „wyłączona").

## 2. Ustawienia w `Preferences`

| Klucz | Typ | Domyślna | Zakres / walidacja | Edytowalne przez WWW | Opis |
|---|---|---|---|---|---|
| `cfg_ver` | UChar | 1 | — | nie | Wersja schematu (do przyszłych migracji) |
| `dev_name` | String | `Smart Home` | 1–32 znaki, bez znaków sterujących | tak | Nazwa urządzenia (strona i ekran) |
| `bulb_ip` | String | `""` | pusty lub poprawny IPv4 | tak (ukryte w trybie symulacji) | Adres prawdziwej żarówki (etap 2) |
| `bulb_poll_s` | UShort | 5 | 2–60 | tak | Co ile sekund ESP odpytuje żarówkę |
| `mock_online` | Bool | true | — | tak (**tylko w trybie symulacji**) | Symulowana dostępność żarówki; `false` wywołuje `BULB_UNREACHABLE` |
| `disp_contrast` | UChar | 128 | 0–255 | tak | Kontrast OLED |
| `disp_timeout_s` | UShort | 0 | 0–3600 (0 = nie wygaszaj) | tak | Wygaszanie ekranu po bezczynności |

Hasło panelu **nie jest** w `Preferences` (patrz §3). Dalsze klucze (gniazdka, pogoda, przyciski) dojdą z funkcjami.

**Uwaga o ekranie:** wygaszanie ma sens (wypalanie OLED), ale aktywny błąd nie powinien być ukrywany. Ekran budzi się przy zmianie błędu. Do potwierdzenia na etapie implementacji.

## 3. Dane spoza `Preferences`

| Dane | Gdzie | Zmiana |
|---|---|---|
| SSID i hasło Wi‑Fi | `secrets.h` (kompilacja) | Zmiana w kodzie + wgranie firmware |
| Hasło panelu (`PANEL_PASSWORD`) | `secrets.h` (kompilacja) | Zmiana w kodzie + wgranie firmware (restart kasuje sesje) |
| Wybór sterownika żarówki (`BULB_DRIVER`) | `config.h` (kompilacja) | Etap 1: `MOCK`; etap 2: konkretny model |

## 4. Zachowanie w sytuacjach szczególnych

**Pierwsze uruchomienie** (brak `cfg_ver`): zapisujemy wartości domyślne i `cfg_ver`.

**Przywrócenie ustawień** (`POST /api/system/reset-settings`):

- Czyszczone jest całe `smarthome`, po czym zapisywane są domyślne.
- Hasło panelu i dane Wi‑Fi nie są ruszane (są w firmware), sesje pozostają ważne.
- Wymaga zalogowania i potwierdzenia (`confirm: true` plus okno w UI).
- Utrata zasilania w trakcie resetu: przy starcie, jeśli brakuje `cfg_ver` lub kluczy, ustawiane są wartości domyślne.

**Błąd odczytu / zapisu:**

- Odczyt: użyj wartości domyślnych i ustaw `CONFIG_LOAD_FAIL`.
- Zapis: nie potwierdzaj zmiany użytkownikowi, zwróć `CONFIG_SAVE_FAIL`, a poprzednie wartości zostają w użyciu.

## 5. Skutki zmian w trakcie pracy

| Ustawienie | Kiedy działa |
|---|---|
| `dev_name`, `disp_*` | Od razu |
| `bulb_ip`, `bulb_poll_s`, `mock_online` | Od razu (restart sterownika żarówki / symulatora) |
