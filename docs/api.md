# Specyfikacja API

## 1. Konwencje

- Kodowanie JSON UTF‑8. Żądania ze zmianą stanu wymagają nagłówka `Content-Type: application/json`.
- Autoryzacja: ciasteczko sesji `sid` ustawiane przy logowaniu ([security.md](security.md)).
- Czas: ESP nie ma zegara czasu rzeczywistego, więc używamy `uptime_s` (sekundy od startu).
- Błąd REST (kody w [errors.md](errors.md)):

```json
{ "error": "CONFIG_INVALID", "message": "Nieprawidłowe dane", "fields": { "bulb_ip": "Nieprawidłowy adres IPv4" } }
```

Pole `fields` występuje tylko przy błędach walidacji.

## 2. REST

| Metoda | Ścieżka | Sesja | Opis |
|---|---|---|---|
| POST | `/api/auth/login` | nie | Logowanie |
| POST | `/api/auth/logout` | tak | Wylogowanie |
| POST | `/api/auth/password` | tak | Zmiana hasła |
| GET | `/api/status` | tak | Migawka stanu systemu |
| GET | `/api/config` | tak | Aktualna konfiguracja |
| PATCH | `/api/config` | tak | Częściowa zmiana konfiguracji |
| POST | `/api/system/reset-settings` | tak | Przywrócenie ustawień domyślnych |

### POST `/api/auth/login`

Żądanie: `{ "password": "..." }`

| Kod | Odpowiedź |
|---|---|
| 200 | `{ "ok": true, "must_change_password": false }` + `Set-Cookie: sid=<token>; HttpOnly; SameSite=Strict; Path=/` |
| 401 | `AUTH_INVALID_PASSWORD` |
| 429 | `AUTH_TOO_MANY_ATTEMPTS` + `retry_after_s` + nagłówek `Retry-After` |

### POST `/api/auth/logout`

200 `{ "ok": true }`. Sesja jest usuwana, a ciasteczko wygaszane. Połączenia WS tej sesji są zamykane.

### POST `/api/auth/password`

Żądanie: `{ "current": "...", "new": "..." }`

- 200: hasło zmienione, **wszystkie sesje unieważnione** (również bieżąca).
- 400 `CONFIG_INVALID` (np. nowe hasło za krótkie), 401 `AUTH_INVALID_PASSWORD` (złe obecne).
- Zapis niepowodzeniem: 500 `CONFIG_SAVE_FAIL`.

### GET `/api/status`

```json
{
  "device": { "name": "Smart Home", "fw": "0.1.0", "uptime_s": 5123 },
  "wifi":   { "connected": true, "rssi": -61, "ip": "192.168.1.50" },
  "bulb":   { "configured": true, "reachable": true, "power": true,
              "brightness": 80, "capabilities": ["power", "brightness"] },
  "errors": [ { "code": "BULB_UNREACHABLE", "since_s": 120 } ],
  "must_change_password": false
}
```

Pole `brightness` występuje tylko, gdy `brightness` ∈ `capabilities`. Gdy żarówka niedostępna, `power` i `brightness` są pominięte lub `null`.

### GET `/api/config` / PATCH `/api/config`

```json
{ "dev_name": "Smart Home", "bulb_ip": "192.168.1.60", "bulb_poll_s": 5,
  "disp_contrast": 128, "disp_timeout_s": 0 }
```

`PATCH` przyjmuje dowolny podzbiór pól. Zasady walidacji: [settings.md](settings.md). Odpowiedzi:

- 200: pełna, zaktualizowana konfiguracja;
- 400 `CONFIG_INVALID` (nic nie zapisano; zmiana jest atomowa, wszystkie pola albo żadne);
- 500 `CONFIG_SAVE_FAIL`.

Hasło **nigdy** nie jest zwracane przez API.

### POST `/api/system/reset-settings`

Żądanie: `{ "confirm": true }`. Przywraca ustawienia domyślne, w tym hasło początkowe, i unieważnia sesje ([settings.md](settings.md) §4). Odpowiedź 200 `{ "ok": true }`. Użytkownik musi zalogować się ponownie.

### Kody odpowiedzi wspólne

| Kod | Znaczenie |
|---|---|
| 400 | Nieprawidłowe żądanie / dane (`BAD_REQUEST`, `CONFIG_INVALID`) |
| 401 | Brak lub wygasła sesja (`AUTH_REQUIRED`, `SESSION_EXPIRED`) |
| 413 | Zbyt duże żądanie (limit 1 KB) |
| 429 | Zbyt wiele prób |
| 500 | Błąd wewnętrzny (`CONFIG_SAVE_FAIL`, `INTERNAL_ERROR`) |
| 503 | Przeciążenie (`TOO_MANY_CLIENTS`) |

## 3. WebSocket `/ws`

Połączenie wymaga ważnej sesji (ciasteczko) i poprawnego nagłówka `Origin`. W przeciwnym razie handshake jest odrzucany (401/403).
Każda wiadomość to obiekt JSON z polem `type`.

### Serwer → klient

**`state`** wysyłany po połączeniu i po każdej zmianie. Zawartość `data` identyczna jak w `GET /api/status`:

```json
{ "type": "state", "data": { "device": {...}, "wifi": {...}, "bulb": {...}, "errors": [...] } }
```

**`error`** zmiana listy błędów:

```json
{ "type": "error", "action": "raised", "code": "BULB_UNREACHABLE", "message": "Żarówka nie odpowiada" }
{ "type": "error", "action": "cleared", "code": "BULB_UNREACHABLE" }
```

**`ack` / `nack`** odpowiedź na polecenie z `id`:

```json
{ "type": "ack", "id": 7 }
{ "type": "nack", "id": 7, "error": "BULB_UNREACHABLE" }
```

### Klient → serwer

**`bulb.set`** wszystkie pola poza `type` i `id` są opcjonalne (przynajmniej jedno wymagane):

```json
{ "type": "bulb.set", "id": 7, "power": true, "brightness": 80 }
```

Pole nieobsługiwane przez żarówkę (spoza `capabilities`) powoduje `nack` z `BAD_REQUEST`.

**`state.get`** prośba o ponowne wysłanie `state`.

### Kody zamknięcia połączenia

| Kod | Znaczenie |
|---|---|
| 1000 | Normalne zamknięcie |
| 4401 | Sesja wygasła, unieważniona lub wylogowano |
| 4429 | Zbyt wiele połączeń / zbyt częste wiadomości |

### Zasady

- `id` to liczba całkowita nadawana przez klienta, unikalna w obrębie połączenia.
- Niepoprawny JSON lub nieznany `type`: serwer ignoruje wiadomość (opcjonalnie odsyła `nack` z `BAD_REQUEST`), połączenie nie jest zrywane.
- Limit: 512 B na wiadomość, maks. ok. 10 poleceń/s na klienta.
