#define BLYNK_TEMPLATE_ID "TMPL63W6MM_Ih"
#define BLYNK_TEMPLATE_NAME "soil moisture"
#define BLYNK_AUTH_TOKEN "R8Tk-o36TvVnd0ORRo6zMz_KNJIt0O-A"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "HI";
char pass[] = "123456789";

// ---- Pin Definitions ----
int soilPin = 34;
int redLED = 18;
int yellowLED = 19;
int greenLED = 21;
int buzzer = 23;

BlynkTimer timer;

void sendSoilData() {

  int value = analogRead(soilPin);
  int moisture = map(value, 0, 4095, 100, 0);

  Serial.print("Moisture: ");
  Serial.print(moisture);
  Serial.println("%");

  // Turn everything OFF first
  digitalWrite(redLED, LOW);
  digitalWrite(yellowLED, LOW);
  digitalWrite(greenLED, LOW);
  digitalWrite(buzzer, LOW);

  String status = "";

  if (moisture < 30) {
    digitalWrite(redLED, HIGH);
    digitalWrite(buzzer, HIGH);
    delay(300);
    digitalWrite(buzzer, LOW);
    status = "Dry";
  }
  else if (moisture < 60) {
    digitalWrite(yellowLED, HIGH);
    status = "Moist";
  }
  else {
    digitalWrite(greenLED, HIGH);
    status = "Wet";
  }

  // Send to Blynk
  Blynk.virtualWrite(V0, moisture);
  Blynk.virtualWrite(V1, status);
}

void setup() {
  Serial.begin(115200);

  pinMode(redLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(3000L, sendSoilData);  // Every 3 seconds
}

void loop() {
  Blynk.run();
  timer.run();
}
