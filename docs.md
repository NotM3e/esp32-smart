# Dokumentacja projektu: system smart home oparty na ESP32

> **Status:** wstępna specyfikacja projektu szkolnego
> 
> 
> **Zakres dokumentu:** założenia, wymagania pierwszej wersji, planowana architektura i kwestie do rozstrzygnięcia
> 

<aside>
<img src="/icons/push-pin_red.svg" alt="/icons/push-pin_red.svg" width="40px" />

**Strony:**

Pinout układu ESP32-D0WD-V3 (rewizja v3.1)

</aside>

## 1. Cel projektu

Celem jest stworzenie systemu smart home opartego na ESP32. Użytkownik ma sterować urządzeniami oraz przeglądać informacje o warunkach w pomieszczeniu i pogodzie na zewnątrz.

System docelowo może obsługiwać automatyzacje, ale **pierwsza wersja nie będzie ich zawierać**. Ma skupić się na działającej kontroli żarówki, połączeniu z domową siecią Wi‑Fi i prostej stronie internetowej.

## 2. Zakres funkcjonalny

### Pierwsza wersja - wymagane

- Połączenie ESP z domową siecią Wi‑Fi.
- Dostęp do strony internetowej systemu w tej samej sieci lokalnej.
- Podstawowa kontrola jednej smart żarówki.
- Prosty ekran pełniący funkcję podglądu, bez menu nawigacyjnego.
- Wyświetlanie komunikatów o błędach, np. utracie połączenia z Wi‑Fi lub niedostępności żarówki.
- Zachowanie ustawień po ponownym uruchomieniu urządzenia.
- Dostęp do szczegółowych ustawień przez stronę internetową.
- Zachowanie ustawień po ponownym uruchomieniu urządzenia, z użyciem `Preferences` na ESP32

### Funkcje planowane na później

- Kontrola smart gniazdek.
- Odczyt temperatury, wilgotności i ciśnienia w pomieszczeniu.
- Pobieranie informacji o pogodzie na zewnątrz z internetowego źródła.
- Wybór lokalizacji dla danych pogodowych.
- Menu na ekranie i konfigurowalne działania przycisków.
- Automatyzacje i harmonogramy.
- Odczyt danych po zdarzeniu lub według harmonogramu co określony czas.

## 3. Architektura

W pierwotnym pomyśle występują dwa urządzenia:

### ESP zarządca

Odpowiada za:

- połączenie z domowym Wi‑Fi;
- udostępnienie strony internetowej w sieci lokalnej;
- przekazywanie poleceń sterujących żarówką;
- wyświetlanie podstawowych informacji na ekranie;
- sygnalizowanie błędów.

### ESP pogodynka - koncepcja do potwierdzenia

Ma docelowo obsługiwać:

- pomiary warunków **wewnątrz pomieszczenia** przy użyciu czujników;
- pobieranie danych o pogodzie **na zewnątrz** z internetowego źródła.

W pierwszej wersji ESP pogodynka nie jest wymagana. Nie ustalono jeszcze, czy będzie osobnym urządzeniem, czy czujniki zostaną podłączone do ESP zarządcy.

### Sieć i dostęp

- Urządzenia mają działać w tej samej domowej sieci Wi‑Fi.
- Strona ma być dostępna wyłącznie w sieci lokalnej, nie z internetu.

## 4. Sprzęt

### Płytka ESP

Podane informacje o układzie:

```
Mikrokontroler:    Espressif ESP32-D0WD-V3, revision v3.1
CPU:               Xtensa LX6, 2 rdzenie, do 240 MHz
Łączność:          Wi‑Fi 2,4 GHz, Bluetooth
Kwarc:             40 MHz
Konwerter USB–UART: QinHeng Electronics CH340
```

To opis układu ESP32, ale nie identyfikuje w pełni płytki deweloperskiej ani jej złącz i wyprowadzeń. Wcześniejsza nazwa „ESP32 CH340” wymaga doprecyzowania: **ESP32 to mikrokontroler, natomiast CH340 może być osobnym układem USB–UART na płytce, używanym m.in. do komunikacji z komputerem**.

### Ekran

- Mały ekran, prawdopodobnie niedotykowy.
- Model, rozmiar, kolor i interfejs nie są jeszcze znane.
- W pierwszej wersji ekran ma służyć do podglądu, bez menu.
- Zakres wyświetlanych danych zostanie ustalony później.

### Przyciski

W pierwotnej specyfikacji przewidziano dwa przyciski:

- krótkie naciśnięcie: około 1–2 sekund lub krócej;
- długie naciśnięcie: około 1–2 sekundy lub dłużej;
- przytrzymanie obu przycisków: ponowne uruchomienie urządzenia.

Dokładny próg między krótkim i długim naciśnięciem nie został ustalony. Obsługa przycisków nie jest wymagana do pierwszej wersji, która ma mieć prosty ekran bez menu.

### Sensory

- Docelowe pomiary: temperatura, wilgotność i ciśnienie w pomieszczeniu.
- Modele czujników nie zostały wybrane.
- Wybór nie powinien opierać się wyłącznie na niskiej cenie - przed zakupem trzeba sprawdzić zgodność z ESP32, interfejs, zakres pomiaru i dostępność dokumentacji.

## 5. Smart żarówki i gniazdka

Nie wybrano jeszcze modeli urządzeń ani sposobu komunikacji. To istotna decyzja projektowa: smart urządzenia mogą używać różnych protokołów i wymagać odmiennych bramek, integracji lub usług producenta. Nie należy zakładać, że każda żarówka z Wi‑Fi będzie sterowana bezpośrednio przez ESP.

Przed zakupem urządzenia należy ustalić:

1. Czy żarówka łączy się przez Wi‑Fi, Zigbee, Bluetooth, Matter czy przez inną metodę?
2. Czy wymaga bramki producenta?
3. Czy da się nią sterować lokalnie, bez konta i chmury producenta?
4. Czy udostępnia udokumentowane API albo współpracuje z wybraną platformą, np. Home Assistant?
5. Czy wymagane funkcje to tylko włączanie i wyłączanie, czy również jasność, kolor i temperaturę barwową?

W pierwszej wersji należy wybrać **jeden konkretny model żarówki** i przetestować jego sposób sterowania przed rozpoczęciem integracji z ESP.

## 6. Strona internetowa

Strona ma być dostępna lokalnie i zapewniać większą kontrolę niż ekran urządzenia.

### Wymagania ustalone

- Wyświetlanie danych systemu.
- Szczegółowa konfiguracja z poziomu strony.
- Proste logowanie oparte na haśle.
- Dostęp tylko z domowej sieci lokalnej.

### Do ustalenia

- Jak użytkownik odnajdzie stronę: stały adres IP, nazwa lokalna czy informacja na ekranie?
- Jakie dokładnie ustawienia można zmieniać?
- Czy strona ma pozwalać wyłącznie na sterowanie, czy również edycję konfiguracji?
- Jak zabezpieczone i przechowywane będzie hasło?
- Co ma się wydarzyć po zmianie hasła lub przywróceniu ustawień?

## 7. Pogoda i pomiary

System ma rozróżniać dwa typy danych:

- **Warunki w pomieszczeniu** - odczyty lokalnych sensorów.
- **Pogoda na zewnątrz** - dane pobierane z zewnętrznego źródła przez internet.

Nie wybrano jeszcze źródła danych pogodowych, lokalizacji ani częstotliwości pobierania. Odczyt może odbywać się po zdarzeniu lub według harmonogramu co określony czas; szczegółowy sposób działania pozostaje do zaprojektowania.

## 8. Konfiguracja i przechowywanie ustawień

- Ustawienia będą przechowywane lokalnie w pamięci ESP32 przy użyciu biblioteki `Preferences`.
- Dane zapisane w `Preferences` zachowują się po wyłączeniu i ponownym włączeniu zasilania, więc do przechowywania konfiguracji nie jest wymagany zewnętrzny serwer.
- Strona internetowa będzie służyć do przeglądania i zmiany ustawień; zmiany będą zapisywane lokalnie przez ESP.
- Zewnętrzny serwer nie jest obecnie potrzebny do przechowywania konfiguracji. Można rozważyć jego użycie w przyszłości, jeśli pojawi się potrzeba synchronizacji lub wspólnego przechowywania danych.
- Należy określić, które ustawienia będą zapisywane oraz jakie wartości domyślne mają zostać użyte przy pierwszym uruchomieniu lub po przywróceniu ustawień.

## 9. Obsługa błędów

Urządzenie powinno informować użytkownika o problemach, w szczególności o:

- braku połączenia z Wi‑Fi;
- niedostępności żarówki;
- błędzie odczytu sensora;
- nieudanym pobraniu danych pogodowych;
- nieprawidłowych ustawieniach lub błędzie zapisu konfiguracji.

Sposób prezentacji komunikatów - ekran, strona internetowa lub oba kanały - pozostaje do określenia.

## 10. Założenia i ograniczenia projektu

- Projekt ma charakter szkolny.
- Pierwsza wersja ma być możliwie prosta.
- Automatyzacje nie są częścią pierwszej wersji.
- Urządzenia nie zostały jeszcze wybrane.
- Dostęp do systemu ma pozostać w sieci domowej.
- Szczegóły ekranu, interfejsu, czujników i źródła pogody są otwarte.

## 11. Decyzje potrzebne przed implementacją

Najpierw należy rozstrzygnąć:

1. Dokładny model płytki ESP32.
2. Konkretny model smart żarówki i dostępny sposób jej sterowania.
3. Czy pierwsza wersja ma używać gotowej integracji, czy komunikować się bezpośrednio z żarówką.
4. Model i typ ekranu.
5. Czy sensory będą częścią pierwszej wersji oraz czy podłączyć je do ESP zarządcy, czy do osobnego ESP pogodynki.
6. Ustalić listę ustawień zapisywanych w `Preferences`, ich wartości domyślne oraz sposób przywracania konfiguracji.
7. Metodę logowania i sposób zmiany hasła.
8. Minimalny zestaw informacji widocznych na ekranie i stronie.
9. Zachowanie urządzenia po utracie Wi‑Fi i po odzyskaniu połączenia.
10. Czy odczyty i pobieranie danych mają być okresowe; jeśli tak, co ile czasu.
