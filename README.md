# Smart home na ESP32

Projekt szkolny: sterowanie smart żarówką przez stronę WWW hostowaną na ESP32.

## Dokumentacja

| Plik | Zawartość |
|---|---|
| [docs/docs.md](docs/docs.md) | Cel, zakres, architektura, sprzęt |
| [docs/pinout.md](docs/pinout.md) | Wyprowadzenia ESP32 i przypisanie pinów w projekcie |
| [docs/web-ui.md](docs/web-ui.md) | Strona internetowa: widoki, pliki, zachowanie |
| [docs/communication.md](docs/communication.md) | Jak przeglądarka, ESP i żarówka się komunikują |
| [docs/api.md](docs/api.md) | Specyfikacja REST i WebSocket |
| [docs/errors.md](docs/errors.md) | Kody błędów i ich prezentacja |
| [docs/settings.md](docs/settings.md) | Ustawienia zapisywane w `Preferences` |
| [docs/security.md](docs/security.md) | Model zagrożeń i wymagania bezpieczeństwa |
| [docs/decisions.md](docs/decisions.md) | Podjęte decyzje i sprawy otwarte |

## Konfiguracja przed pierwszym wgraniem

1. Skopiuj `firmware/secrets.example.h` jako `firmware/secrets.h`.
2. Uzupełnij SSID i hasło Wi‑Fi oraz hasło panelu (`PANEL_PASSWORD`).
3. **Nie commituj `secrets.h`** (jest w `.gitignore`).
4. Wgraj firmware, a następnie system plików LittleFS (`firmware/data/`).

## Zmiana hasła panelu

Hasło jest stałą w `secrets.h`. Aby je zmienić, edytuj plik i wgraj firmware ponownie.
