#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

#define LED1 2
#define LED2 4
#define LED3 5

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32_LED_CTRL");

  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);

  digitalWrite(LED1, LOW);
  digitalWrite(LED2, LOW);
  digitalWrite(LED3, LOW);
}

void loop() {
 if (SerialBT.available()) {
    char cmd = SerialBT.read();

    switch(cmd) {
      case '1': digitalWrite(LED1, HIGH); break;
      case '2': digitalWrite(LED1, LOW); break;

      case '3': digitalWrite(LED2, HIGH); break;
      case '4': digitalWrite(LED2, LOW); break;

      case '5': digitalWrite(LED3, HIGH); break;
      case '6': digitalWrite(LED3, LOW); break;

      case '0':
        digitalWrite(LED1, LOW);
        digitalWrite(LED2, LOW);
        digitalWrite(LED3, LOW);
        break;
    }
  }
}
