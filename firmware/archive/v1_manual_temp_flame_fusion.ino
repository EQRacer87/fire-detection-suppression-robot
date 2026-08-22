#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

// ------- Flame sensor -------
#define FLAME_PIN 34

// ------- Temperature sensor -------
#define TEMP_PIN 33
#define TEMP_THRESHOLD 35   // degrees C - adjust based on your sensor + testing

// ------- Buzzer (alarm) -------
#define BUZZER_PIN 4

// ------- Fan (extinguisher) -------
#define FAN_PIN 2

// ------- Motors (ENA/ENB jumpered on the L298N - always full speed) -------
#define IN1 13
#define IN2 12
#define IN3 27
#define IN4 26

void setup() {
  Serial.begin(115200);
  SerialBT.begin("Pradcar");
  Serial.println("Bluetooth started, pair it from the app!");

  pinMode(FLAME_PIN, INPUT);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopMotors();
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(FAN_PIN, LOW);
}

void loop() {
  bool flame = (digitalRead(FLAME_PIN) == LOW);   // LOW = fire detected
  float tempC = readTemperature();
  bool fireConfirmed = flame && (tempC > TEMP_THRESHOLD);

  if (fireConfirmed) {
    // Fire confirmed by both sensors -> take over from manual driving
    stopMotors();
    soundAlarm();
    extinguishFire();
  } else {
    noAlarm();

    // Manual driving via Bluetooth app
    if (SerialBT.available()) {
      char value = SerialBT.read();
      Serial.println(value);

      if (value == 'U') {
        carForward();
      } else if (value == 'D') {
        carBackward();
      } else if (value == 'L') {
        carLeft();
      } else if (value == 'R') {
        carRight();
      } else {
        stopMotors();
      }
    }
  }

  delay(150);
}

// ---------------- Sensors ----------------

float readTemperature() {
  int raw = analogRead(TEMP_PIN);
  float voltage = raw * (3.3 / 4095.0);
  float tempC = voltage * 100;   // formula for LM35; adjust if using a different sensor
  return tempC;
}

// ---------------- Alarm (Buzzer) ----------------

void soundAlarm() {
  digitalWrite(BUZZER_PIN, HIGH);
}

void noAlarm() {
  digitalWrite(BUZZER_PIN, LOW);
}

// ---------------- Firefighting ----------------

void extinguishFire() {
  digitalWrite(FAN_PIN, HIGH);
  delay(3000);              // blow for 3 seconds, then recheck
  digitalWrite(FAN_PIN, LOW);
}

// ---------------- Motors ----------------

void carForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void carBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void carLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void carRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
