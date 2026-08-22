#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

// L293D Motor Pins
#define IN1 25
#define IN2 26
#define IN3 27
#define IN4 14

// Flame Sensor
#define FLAME_SENSOR 34
#define FIRE_DETECTED LOW

// Fan (extinguisher)
// NOTE: this pin was left unset in the original file (a compile error).
// Set to 23 to match the pin used for the fan in the previous version -
// double check this against your actual wiring before flashing.
#define FAN_PIN 23

// Buzzer (alarm)
#define BUZZER_PIN 22

bool automaticMode = false;

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32_FIRE_ROBOT 1");

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(FLAME_SENSOR, INPUT);
  pinMode(FAN_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  stopRobot();
  fanOff();
  buzzerOff();

  Serial.println("FIRE SAFETY ROBOT 1");
  SerialBT.println("FIRE SAFETY ROBOT READY");
  SerialBT.println("M = Manual");
  SerialBT.println("A = Automatic");
}

void forwardRobot() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backwardRobot() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void leftRobot() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void rightRobot() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopRobot() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void fanOn() {
  digitalWrite(FAN_PIN, HIGH);
  Serial.println("FAN ON");
  SerialBT.println("FAN ON");
}

void fanOff() {
  digitalWrite(FAN_PIN, LOW);
  Serial.println("FAN OFF");
  SerialBT.println("FAN OFF");
}

void buzzerOn() {
  digitalWrite(BUZZER_PIN, HIGH);
  Serial.println("BUZZER ON");
  SerialBT.println("BUZZER ON");
}

void buzzerOff() {
  digitalWrite(BUZZER_PIN, LOW);
  Serial.println("BUZZER OFF");
  SerialBT.println("BUZZER OFF");
}

void automaticFireControl() {
  int fireState = digitalRead(FLAME_SENSOR);

  Serial.print("Flame Sensor: ");
  Serial.println(fireState);

  if (fireState == FIRE_DETECTED) {
    Serial.println("FIRE DETECTED!");
    SerialBT.println("FIRE DETECTED!");

    stopRobot();
    fanOn();
    buzzerOn();
  } else {
    Serial.println("NO FIRE");

    stopRobot();
    fanOff();
    buzzerOff();
  }
}

void processCommand(char command) {
  switch (command) {
    case 'M':
    case 'm':
      automaticMode = false;
      stopRobot();
      fanOff();
      buzzerOff();
      SerialBT.println("MANUAL MODE");
      break;

    case 'A':
    case 'a':
      automaticMode = true;
      stopRobot();
      SerialBT.println("AUTOMATIC MODE");
      break;

    case 'F':
    case 'f':
      if (!automaticMode) {
        forwardRobot();
        SerialBT.println("FORWARD");
      }
      break;

    case 'B':
    case 'b':
      if (!automaticMode) {
        backwardRobot();
        SerialBT.println("BACKWARD");
      }
      break;

    case 'L':
    case 'l':
      if (!automaticMode) {
        leftRobot();
        SerialBT.println("LEFT");
      }
      break;

    case 'R':
    case 'r':
      if (!automaticMode) {
        rightRobot();
        SerialBT.println("RIGHT");
      }
      break;

    case 'S':
    case 's':
      stopRobot();
      SerialBT.println("ROBOT STOP");
      break;

    case 'C':
    case 'c':
      if (!automaticMode) {
        fanOn();
      }
      break;

    case 'X':
    case 'x':
      if (!automaticMode) {
        fanOff();
      }
      break;

    default:
      SerialBT.println("UNKNOWN COMMAND");
      break;
  }
}

void loop() {
  if (SerialBT.available()) {
    char command = SerialBT.read();
    Serial.print("Received: ");
    Serial.println(command);
    processCommand(command);
  }

  if (automaticMode) {
    automaticFireControl();
  }

  delay(200);
}
