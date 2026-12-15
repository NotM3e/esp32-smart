#include <WiFi.h>
#include <WebServer.h>

const char* WIFI_SSID     = "rootXiaomi";
const char* WIFI_PASSWORD = "66221MAo";

WebServer server(80);
bool bulbOn = false;

void sendStatus() {
  server.sendHeader("Access-Control-Allow-Origin", "*"); // pozwala stronie z innego adresu pytać płytkę
  String json = String("{\"on\":") + (bulbOn ? "true" : "false") + "}";
  server.send(200, "application/json", json);
}

void handleToggle() {
  bulbOn = !bulbOn;
  Serial.println(bulbOn ? "Zarowka: ON" : "Zarowka: OFF");
  sendStatus();
}

void setup() {
  Serial.begin(115200);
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
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.printf("Nie polaczono, status = %d\n", WiFi.status());
    return; // na razie bez serwera
  }

  Serial.print("Adres IP: ");
  Serial.println(WiFi.localIP());

  server.on("/api/status", HTTP_GET, sendStatus);
  server.on("/api/toggle", HTTP_POST, handleToggle);
  server.begin();
}

void loop() {
  server.handleClient();
}