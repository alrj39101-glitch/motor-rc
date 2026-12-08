// DC Motor Ramp Controller with Current Sense (Arduino)
#include <Arduino.h>

const uint8_t PIN_PWM = 9;
const uint8_t PIN_IN1 = 7;
const uint8_t PIN_IN2 = 8;
const uint8_t PIN_CSENSE = A0; // Lectura analógica de shunt / sensor de corriente

const int TARGET_SPEED = 180;     // -255 a 255
const int STEP_SIZE = 5;          // Incremento por paso de rampa
const unsigned long RAMP_MS = 20; // Intervalo entre pasos

int currentSpeed = 0;
unsigned long lastRampTime = 0;
unsigned long lastLogTime = 0;

void applyMotorOutput(int speed) {
  speed = constrain(speed, -255, 255);
  if (speed > 0) {
    digitalWrite(PIN_IN1, HIGH);
    digitalWrite(PIN_IN2, LOW);
    analogWrite(PIN_PWM, speed);
  } else if (speed < 0) {
    digitalWrite(PIN_IN1, LOW);
    digitalWrite(PIN_IN2, HIGH);
    analogWrite(PIN_PWM, -speed);
  } else {
    digitalWrite(PIN_IN1, LOW);
    digitalWrite(PIN_IN2, LOW);
    analogWrite(PIN_PWM, 0);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_PWM, OUTPUT);
  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);
  applyMotorOutput(0);
}

void loop() {
  unsigned long now = millis();

  // Rampa suave hacia TARGET_SPEED
  if (now - lastRampTime >= RAMP_MS) {
    lastRampTime = now;
    if (currentSpeed < TARGET_SPEED) {
      currentSpeed = min(currentSpeed + STEP_SIZE, TARGET_SPEED);
    } else if (currentSpeed > TARGET_SPEED) {
      currentSpeed = max(currentSpeed - STEP_SIZE, TARGET_SPEED);
    }
    applyMotorOutput(currentSpeed);
  }

  // Monitoreo periódico por Serial
  if (now - lastLogTime >= 250) {
    lastLogTime = now;
    int rawSense = analogRead(PIN_CSENSE);
    float voltage = (rawSense / 1023.0f) * 5.0f;
    Serial.print("Speed: ");
    Serial.print(currentSpeed);
    Serial.print(" | SenseV: ");
    Serial.println(voltage, 3);
  }
}