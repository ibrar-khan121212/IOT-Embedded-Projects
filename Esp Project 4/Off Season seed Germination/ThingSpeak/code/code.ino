#include <WiFi.h>
#include <ThingSpeak.h>
#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT11

#define SOIL_PIN 34
#define RELAY_PELTIER 18
#define RELAY_FAN 19

DHT dht(DHTPIN, DHTTYPE);

const char* ssid = "Ibrarkhan";
const char* password = "12345678";

WiFiClient client;

unsigned long channelID = 3289106;
const char* writeAPIKey = "OD53Y6WXDK1DT4LR";

void setup()
{
  Serial.begin(115200);

  pinMode(RELAY_PELTIER, OUTPUT);
  pinMode(RELAY_FAN, OUTPUT);

  digitalWrite(RELAY_PELTIER, HIGH);
  digitalWrite(RELAY_FAN, HIGH);

  dht.begin();

  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println("Connected!");

  ThingSpeak.begin(client);
}

void loop()
{
  float temp = dht.readTemperature();
  float humidity = dht.readHumidity();

  int soil = analogRead(SOIL_PIN);
  int moisture = map(soil, 0, 4095, 100, 0);

  Serial.print("Temp: ");
  Serial.println(temp);

  Serial.print("Humidity: ");
  Serial.println(humidity);

  Serial.print("Soil Moisture: ");
  Serial.println(moisture);

  // Temperature control
  if(temp > 30)
  {
    digitalWrite(RELAY_FAN, LOW);
  }
  else
  {
    digitalWrite(RELAY_FAN, HIGH);
  }

  if(temp < 20)
  {
    digitalWrite(RELAY_PELTIER, LOW);
  }
  else
  {
    digitalWrite(RELAY_PELTIER, HIGH);
  }

  // Send data to ThingSpeak
  ThingSpeak.setField(1, temp);
  ThingSpeak.setField(2, humidity);
  ThingSpeak.setField(3, moisture);

  int status = ThingSpeak.writeFields(channelID, writeAPIKey);

  if(status == 200)
  {
    Serial.println("Data sent to ThingSpeak");
  }
  else
  {
    Serial.println("Error sending data");
  }

  delay(15000); // ThingSpeak requires 15 sec delay
}
