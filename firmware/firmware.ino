#include <U8g2lib.h>
#include <WiFi.h>
#include <WebServer.h>

const char* WIFI_SSID     = "rootXiaomi";
const char* WIFI_PASSWORD = "66221MAo";

const int LED_PIN = 2; // niebieska dioda na płytce

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

WebServer server(80);
bool bulbOn = false;

// Wyświetla dwie linie wyśrodkowane na ekranie
void displayOnScreen(const char* linia1, const char* linia2) {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB10_tr);

  int w1 = u8g2.getStrWidth(linia1);
  int w2 = u8g2.getStrWidth(linia2);

  u8g2.drawStr(max(0, (128 - w1) / 2), 28, linia1);
  u8g2.drawStr(max(0, (128 - w2) / 2), 48, linia2);

  u8g2.sendBuffer();
}

// Ustawia ekran i diodę zgodnie ze stanem żarówki
void showBulbStatus() {
  displayOnScreen("Zarowka:", bulbOn ? "WLACZONA" : "WYLACZONA");
  digitalWrite(LED_PIN, bulbOn ? HIGH : LOW);
}

void sendStatus() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  String json = String("{\"on\":") + (bulbOn ? "true" : "false") + "}";
  server.send(200, "application/json", json);
}

void handleToggle() {
  bulbOn = !bulbOn;
  Serial.println(bulbOn ? "Zarowka: ON" : "Zarowka: OFF");
  showBulbStatus();
  sendStatus();
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  u8g2.begin();
  displayOnScreen("Start", "...");
  delay(2000); // czas na otwarcie monitora

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  Serial.println("Szukam sieci...");
  int n = WiFi.scanNetworks();
  for (int i = 0; i < n; i++) {
    Serial.printf("%d: %s (sygnal %d dBm, kanal %d)\n",
                  i, WiFi.SSID(i).c_str(), WiFi.RSSI(i), WiFi.channel(i));
  }

  Serial.printf("Lacze z: %s\n", WIFI_SSID);
  displayOnScreen("Laczenie", "z Wi-Fi...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) {
    digitalWrite(LED_PIN, !digitalRead(LED_PIN)); // miganie podczas łączenia
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.printf("Nie polaczono, status = %d\n", WiFi.status());
    digitalWrite(LED_PIN, LOW);
    displayOnScreen("Brak Wi-Fi", "Blad polaczenia");
    return; // na razie bez serwera
  }

  String ip = WiFi.localIP().toString();
  Serial.print("Adres IP: ");
  Serial.println(ip);

  displayOnScreen("Adres IP:", ip.c_str());
  delay(3000); // pokaż IP przez 3 s

  server.on("/api/status", HTTP_GET, sendStatus);
  server.on("/api/toggle", HTTP_POST, handleToggle);
  server.begin();

  showBulbStatus();
}

void loop() {
  server.handleClient();
}