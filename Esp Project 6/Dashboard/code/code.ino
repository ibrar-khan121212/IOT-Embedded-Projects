#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

// -------- Wi-Fi credentials --------
const char* ssid = "Ptcl Home";
const char* password = "894c33e66";

// -------- DHT Sensor Setup --------
#define DHTPIN 4         // DHT sensor pin
#define DHTTYPE DHT11    // DHT 11 sensor
DHT dht(DHTPIN, DHTTYPE);

// -------- Web Server on port 80 --------
WebServer server(80);

// Function to generate HTML dashboard
String generateDashboard() {
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  String html = "<!DOCTYPE html><html>";
  html += "<head><title>ESP32 Dashboard</title>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<style>";
  html += "body { font-family: Arial; text-align: center; background: #f2f2f2; }";
  html += "h1 { color: #333; }";
  html += ".card { background: #fff; padding: 20px; margin: 20px auto; border-radius: 10px; width: 300px; box-shadow: 0 4px 6px rgba(0,0,0,0.1); }";
  html += ".data { font-size: 24px; margin: 10px 0; }";
  html += "</style></head>";
  html += "<body>";
  html += "<h1>ESP32 Web Dashboard</h1>";
  html += "<div class='card'><p class='data'>Welcome, Ibrar Khan!</p></div>";
  html += "<div class='card'><p class='data'>Temperature: " + String(temp) + " °C</p></div>";
  html += "<div class='card'><p class='data'>Humidity: " + String(hum) + " %</p></div>";
  html += "<div class='card'><p class='data'>IP Address: " + WiFi.localIP().toString() + "</p></div>";
  html += "</body></html>";
  return html;
}

// -------- Root Handler --------
void handleRoot() {
  server.send(200, "text/html", generateDashboard());
}

// -------- Setup --------
void setup() {
  Serial.begin(115200);
  dht.begin();

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("Connected to WiFi");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot); // Route /
  server.begin();
  Serial.println("HTTP server started");
}

// -------- Loop --------
void loop() {
  server.handleClient();
}
