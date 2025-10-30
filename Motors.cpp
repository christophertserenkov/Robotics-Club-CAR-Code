#include "Motors.h"

Motors::Motors(int A1, int A2, int B1, int B2, int pwmA, int pwmB) {
  this->motorA1 = A1;
  this->motorA2 = A2;
  this->motorB1 = B1;
  this->motorB2 = B2;
  this->pwmA = pwmA;
  this->pwmB = pwmB;
}

void Motors::begin() {
  pinMode(motorA1, OUTPUT);
  pinMode(motorA2, OUTPUT);
  pinMode(motorB1, OUTPUT);
  pinMode(motorB2, OUTPUT);
  pinMode(pwmA, OUTPUT);
  pinMode(pwmB, OUTPUT);
}

void Motors::write(int leftSpeed, int rightSpeed) {
  // Set left motor direction
  if (leftSpeed > 0) {
      digitalWrite(motorA1, HIGH);
      digitalWrite(motorA2, LOW);
  } else {
      digitalWrite(motorA1, LOW);
      digitalWrite(motorA2, HIGH);
  }

  // Set right motor direction
  if (rightSpeed > 0) {
      digitalWrite(motorB1, HIGH);
      digitalWrite(motorB2, LOW);
  } else {
      digitalWrite(motorB1, LOW);
      digitalWrite(motorB2, HIGH);
  }

  // Set motor speed constraining it between 0 and 255
  analogWrite(pwmA, constrain(abs(leftSpeed), 0, 255));
  analogWrite(pwmB, constrain(abs(rightSpeed), 0, 255));
}