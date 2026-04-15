#define CUSTOM_SETTINGS
#define INCLUDE_GAMEPAD_MODULE
#include <DabbleESP32.h>

// Motor driver pins
int ENA = 14;   // Right motor speed
int ENB = 32;   // Left motor speed

int IN1 = 27;   // Right motor forward
int IN2 = 26;   // Right motor backward

int IN3 = 25;   // Left motor forward
int IN4 = 33;   // Left motor backward

void setup() {
  Serial.begin(115200);
  Dabble.begin("ESP32-Car-No-Servo");

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
}

void stopCar() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

void loop() {
  Dabble.processInput();

  int speed = 230;  // motor speed

  // -------- FORWARD --------
  if (GamePad.isLeftPressed()) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    analogWrite(ENA, speed);
    analogWrite(ENB, speed);
  }

  // -------- BACKWARD --------
  else if (GamePad.isRightPressed()) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    analogWrite(ENA, speed);
    analogWrite(ENB, speed);
  }

  // -------- LEFT --------
  else if (GamePad.isUpPressed()) {
    digitalWrite(IN1, HIGH);  // right wheel forward
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);   // left wheel backward
    digitalWrite(IN4, HIGH);
    analogWrite(ENA, speed);
    analogWrite(ENB, speed);
  }

  // -------- RIGHT --------
  else if (GamePad.isDownPressed()) {
    digitalWrite(IN1, LOW);   // right wheel backward
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, HIGH);  // left wheel forward
    digitalWrite(IN4, LOW);
    analogWrite(ENA, speed);
    analogWrite(ENB, speed);
  }

  // -------- STOP --------
  else {
    stopCar();
  }
}