
#include <Arduino.h>

const int ledPins[4] = {3, 6, 5, 9};
const int vrPins[4] = {A0, A1, A2, A3};

bool ledState[4] = {false, false, false, false};

void setup() {
  Serial.begin(9600);

  for (int i = 0; i < 4; i++) {
    pinMode(ledPins[i], OUTPUT);
    analogWrite(ledPins[i], 0);
  }
}

void loop() {
  static char command[5];
  static byte index = 0;

  while (Serial.available()) {
    char c = Serial.read();

    if (c == '\n') {
      if (index == 4) {
        for (int i = 0; i < 4; i++) {
          ledState[i] = (command[i] == '1');
        }
      }
      index = 0;
    }
    else if (c != '\r') {
      if (index < 4) {
        command[index++] = c;
      } else {
        index = 0;
      }
    }
  }

  for (int i = 0; i < 4; i++) {
    int value = analogRead(vrPins[i]);
    int brightness = map(value, 0, 1023, 0, 255);

    analogWrite(
      ledPins[i],
      ledState[i] ? brightness : 0
    );
  }

  for (int i = 0; i < 4; i++) {
    int value = analogRead(vrPins[i]);
    Serial.print(map(value, 0, 1023, 0, 100));

    if (i < 3) Serial.print(",");
  }

  Serial.println();
  delay(100);
}
