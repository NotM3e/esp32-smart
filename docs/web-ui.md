# Strona internetowa

## 1. Założenia

- Strona to zestaw plików statycznych w **LittleFS** na ESP32. Dane i sterowanie idą przez [API](api.md).
- Czysty HTML/CSS/JavaScript, bez frameworków. Zadnych zasobów zewnętrznych (CDN, czcionki Google), bo sieć szkolna może je blokować, a urządzenie ma działać bez internetu.
- Podejście *mobile‑first*: uczniowie będą używać głównie telefonów.
- Język interfejsu: polski.
- Orientacyjny budżet rozmiaru: całość < 100 KB.

## 2. Pliki (`firmware/data/`)

```
index.html       — punkt wejścia: sprawdza sesję, przekierowuje
login.html       — logowanie
app.html         — podgląd i sterowanie żarówką
settings.html    — ustawienia, zmiana hasła, reset
css/style.css
js/common.js     — wrapper na fetch, obsługa 401, mapa kod→komunikat
js/ws.js         — klient WebSocket (łączenie, ponawianie, zdarzenia)
js/app.js
js/settings.js
```

## 3. Mapa stron

| Ścieżka | Dostęp | Opis |
|---|---|---|
| `/` | publiczny | Przekierowanie: sesja ważna → `/app.html`, brak → `/login.html` |
| `/login.html` | publiczny | Formularz hasła |
| `/app.html` | sesja | Podgląd stanu, sterowanie żarówką, błędy |
| `/settings.html` | sesja | Konfiguracja, zmiana hasła, przywrócenie ustawień |

Pliki statyczne są publiczne (nie zawierają danych). Ochrona dotyczy `/api/*` i `/ws` ([security.md](security.md)). Strona bez sesji wyświetli się, ale nie pobierze danych i przekieruje do logowania.

## 4. Widoki

### 4.1 Logowanie

- Jedno pole: hasło. Przycisk „Zaloguj".
- Komunikaty:
  - złe hasło: „Nieprawidłowe hasło";
  - zablokowanie: „Zbyt wiele prób. Spróbuj za N s" (licznik z `retry_after_s`).
- Po zalogowaniu, jeśli `must_change_password = true`, przekierowanie na `/settings.html` z wymuszeniem zmiany hasła. Do czasu zmiany `/app.html` jest niedostępne.

### 4.2 Panel (podgląd)

- Pasek stanu: połączenie z ESP (WebSocket), RSSI Wi‑Fi, nazwa urządzenia.
- Karta żarówki:
  - przełącznik wł./wył. (zawsze, jeśli `power` ∈ `capabilities`);
  - suwak jasności tylko jeśli `brightness` ∈ `capabilities`;
  - w v1 nie ma koloru ani temperatury barwowej, dopóki nie wybrano żarówki.
- Baner błędów: lista aktywnych błędów ([errors.md](errors.md)), najwyższy priorytet na górze.
- Link „Ustawienia" i przycisk „Wyloguj".
- Miejsce na przyszłe sekcje (gniazdka, czujniki, pogoda): w v1 ukryte.

**Zachowanie sterowania:**

1. Użytkownik zmienia kontrolkę, a UI wysyła `bulb.set` z `id`.
2. Kontrolka przechodzi w stan „oczekiwanie" (bez optymistycznej zmiany).
3. `ack` oznacza sukces, a faktyczny stan przychodzi w zdarzeniu `state`.
4. `nack` lub brak odpowiedzi przez 5 s: kontrolka wraca do ostatniego znanego stanu i pokazuje błąd.
5. Suwak jasności wysyła polecenia z ograniczeniem (maks. 1 na 200 ms), żeby nie zalać ESP.

### 4.3 Ustawienia

- Formularz pól z [settings.md](settings.md) (nazwa urządzenia, IP żarówki, interwał odpytywania, kontrast i wygaszanie ekranu).
- Walidacja po stronie klienta (wygoda) **i** serwera (wiążąca). Błędy pól z odpowiedzi `CONFIG_INVALID` wyświetlane przy polach.
- Zapis: `PATCH /api/config`, wysyłane są tylko zmienione pola. Komunikat „Zapisano" lub błąd `CONFIG_SAVE_FAIL`.
- Zmiana hasła: pola „obecne", „nowe", „powtórz nowe". Po sukcesie wszystkie sesje są unieważnione i następuje przekierowanie do logowania.
- „Przywróć ustawienia domyślne": okno potwierdzenia z opisem skutków ([settings.md](settings.md) §4).

## 5. Obsługa połączenia i błędów w przeglądarce

- Utrata WebSocket: baner „Utracono połączenie z urządzeniem", kontrolki zablokowane, ponawianie z rosnącym odstępem ([communication.md](communication.md) §5). Ten błąd jest wykrywany po stronie klienta (`WS_DISCONNECTED`).
- Odpowiedź 401 z dowolnego API lub zamknięcie WS kodem 4401: przekierowanie do `/login.html`.
- Wszystkie teksty od użytkownika (np. nazwa urządzenia) wstawiane przez `textContent`, **nigdy** `innerHTML` ([security.md](security.md)).

## 6. Wsparcie przeglądarek

Aktualne wersje Chrome, Firefox, Safari (desktop i mobile). Bez wsparcia dla starszych przeglądarek.
