#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT11

#define SOIL_PIN 34
#define RELAY_PELTIER 18
#define RELAY_FAN 19

DHT dht(DHTPIN, DHTTYPE);

void setup()
{
  Serial.begin(115200);

  pinMode(RELAY_PELTIER, OUTPUT);
  pinMode(RELAY_FAN, OUTPUT);

  digitalWrite(RELAY_PELTIER, HIGH);
  digitalWrite(RELAY_FAN, HIGH);

  dht.begin();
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

  Serial.print("Soil: ");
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

  delay(2000);
}
