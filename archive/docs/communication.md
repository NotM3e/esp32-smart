# Komunikacja

## 1. Kanały

| Kanał | Technologia | Do czego |
|---|---|---|
| Pliki strony | HTTP GET, LittleFS | HTML, CSS, JS |
| Operacje jednorazowe | REST (JSON) | logowanie, konfiguracja, hasło, reset, migawka stanu |
| Na żywo | WebSocket (`/ws`, JSON) | stan systemu, zdarzenia błędów, polecenia sterujące |
| ESP → żarówka | zależy od modelu (do ustalenia) | sterowanie i odczyt stanu |

Zasada podziału: **REST dla stanu trwałego i konfiguracji, WebSocket dla zdarzeń i sterowania na żywo.** Pełna specyfikacja: [api.md](api.md).

## 2. Znajdowanie strony

- Po połączeniu z Wi‑Fi ESP pokazuje na ekranie adres `http://<IP>` (port 80).
- Adres IP z DHCP może się zmieniać po restarcie lub wygaśnięciu dzierżawy. Jeśli szkoła pozwala, warto poprosić o rezerwację adresu dla ESP.
- mDNS nie jest używany w v1 (w sieciach szkolnych często zablokowany). Można dodać później jako uzupełnienie.

## 3. Warstwa abstrakcji żarówki

Żeby wybór modelu żarówki nie zmieniał API ani strony, firmware ma interfejs sterownika:

- `begin()` inicjalizacja;
- `readState()` odczyt stanu (power, brightness…) lub błąd;
- `setPower(bool)`, `setBrightness(0–100)` — ustawienie;
- `capabilities()` lista obsługiwanych funkcji (`power`, `brightness`, później `color_temp`, `color`);
- `isReachable()` dostępność.

Dla każdego modelu powstaje jeden sterownik. Reszta systemu zna tylko ten interfejs.

## 4. Przepływy

### 4.1 Pierwsze wejście i logowanie

1. Użytkownik wpisuje `http://<IP>` z ekranu ESP.
2. `index.html` wywołuje `GET /api/status`. Odpowiedź 401 oznacza przekierowanie do `login.html`.
3. Użytkownik wysyła `POST /api/auth/login`.
4. ESP weryfikuje hasło i limity prób, tworzy sesję i odsyła `Set-Cookie`.
5. Strona przechodzi do `app.html` (lub do ustawień, gdy trzeba zmienić hasło).
6. `app.html` otwiera WebSocket `/ws` (ciasteczko wysyła się automatycznie).
7. ESP weryfikuje sesję i `Origin`, a następnie wysyła pełny `state`.

### 4.2 Włączenie żarówki

1. Użytkownik przełącza kontrolkę, a przeglądarka wysyła przez WS `bulb.set` z `id`.
2. ESP sprawdza sesję i poprawność polecenia.
3. ESP wywołuje sterownik żarówki.
4. Sukces: ESP odsyła `ack` (`id`) i rozsyła **do wszystkich klientów** `state`.
5. Porażka: ESP odsyła `nack` z kodem (`BULB_UNREACHABLE`, `BULB_CMD_FAILED`) i ustawia lub aktualizuje błąd systemowy.

### 4.3 Zmiana stanu poza systemem

ESP co `bulb_poll_s` sekund odpytuje żarówkę. Jeśli stan lub dostępność się zmieniły (np. ktoś użył aplikacji producenta), ESP wysyła `state` do wszystkich klientów i odświeża ekran.

### 4.4 Błąd systemowy

1. ESP wykrywa błąd (np. brak odpowiedzi żarówki 3 razy z rzędu).
2. Dodaje kod do listy aktywnych błędów, pokazuje go na ekranie i wysyła przez WS zdarzenie `error` (`raised`) oraz `state`.
3. Gdy przyczyna ustąpi: `error` (`cleared`).

### 4.5 Utrata Wi‑Fi

1. ESP wykrywa rozłączenie i ustawia `WIFI_LOST` (widoczny **tylko na ekranie**).
2. Przeglądarki tracą WS i pokazują `WS_DISCONNECTED`.
3. ESP próbuje połączyć się ponownie (patrz §6).
4. Po powrocie Wi‑Fi: błąd znika, a klienci łączą się sami i dostają `state`.

### 4.6 Wygaśnięcie sesji

REST zwraca 401. W WS serwer zamyka połączenie kodem 4401. Strona przekierowuje do logowania.

### 4.7 Zmiana ustawień

1. `PATCH /api/config`.
2. ESP waliduje, zapisuje w `Preferences`, sprawdza wynik zapisu.
3. Sukces: 200 i aktualna konfiguracja. Porażka: 400 `CONFIG_INVALID` lub 500 `CONFIG_SAVE_FAIL`.
4. Zmiana wpływająca na działanie (np. `bulb_ip`) jest stosowana od razu bez restartu.

## 5. Połączenie WebSocket

- **Ponawianie po stronie klienta:** odstępy 1 s → 2 s → 4 s → 8 s → maks. 10 s. Reset po udanym połączeniu.
- Po każdym połączeniu serwer wysyła pełny `state`, więc klient nie musi pytać REST‑em.
- **Wykrywanie martwych połączeń:** ESP cyklicznie czyści nieaktywnych klientów (`cleanupClients`), a ping/pong protokołu WS co ok. 15–30 s.
- **Limit klientów:** maks. 4 jednocześnie (propozycja, pamięć RAM ESP32 jest ograniczona). Przy przekroczeniu nowe połączenie jest odrzucane (`TOO_MANY_CLIENTS`).
- **Rozmiar wiadomości:** maks. 512 B, większe są odrzucane.
- **Równoczesne sterowanie:** wygrywa ostatnie polecenie, a każda zmiana jest rozsyłana do wszystkich.

## 6. Połączenie Wi‑Fi (ESP)

- Start: próba połączenia z danymi z `secrets.h`; limit czasu np. 20 s. Niepowodzenie ustawia `WIFI_CONNECT_FAIL`, a próby są ponawiane co kilka sekund.
- Utrata: automatyczne ponowienie z rosnącym odstępem (maks. ok. 30 s). Ekran pokazuje status.
- Serwer WWW i WS działają dopiero po uzyskaniu IP.
- Stany Wi‑Fi: `CONNECTING` → `CONNECTED` → `LOST` → `CONNECTING`…
