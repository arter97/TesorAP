#include <ESP8266WiFi.h>

WiFiServer server(1234);

void setup() {
  Serial.begin(115200);

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  WiFi.mode(WIFI_AP);
  WiFi.setOutputPower(10);
  WiFi.softAP("Tesor_AP");
  WiFi.setSleepMode(WIFI_LIGHT_SLEEP);

  Serial.println();
  Serial.println("Access Point started.");
  Serial.print("IP address: ");
  Serial.println(WiFi.softAPIP());

  server.begin();

  digitalWrite(LED_BUILTIN, HIGH);
}

void loop() {
  digitalWrite(LED_BUILTIN, LOW);
  delay(50);
  digitalWrite(LED_BUILTIN, HIGH);
  delay(5000);

  WiFiClient client = server.available();
  if (!client)
    return;

  Serial.print("Client connected: ");
  Serial.println(client.remoteIP());

  if (client.available()) {
    String msg = client.readStringUntil('\n');
    msg.trim();

    Serial.print("Received: ");
    Serial.println(msg);

    if (msg.indexOf("TesorStarted") != -1) {
      Serial.println("ACK received -> disabling AP");
      client.stop();
      WiFi.mode(WIFI_OFF);
      ESP.deepSleep(0);
    }
  }

  Serial.println("Client disconnected");
}
