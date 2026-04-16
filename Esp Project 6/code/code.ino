#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "Sajjad Ahmad";
const char* password = "12345678";

WebServer server(80);

void handleRoot() {
  server.send(200, "text/html",
              "<h1>ESP32 Web Server</h1>"
              "<p>Ibrar Khan Welcome</p>");
}

void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("Connected to WiFi");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);

  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}
