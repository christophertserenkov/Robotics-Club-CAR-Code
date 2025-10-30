#ifndef MOTORS_H
#define MOTORS_H

#include <Arduino.h>

class Motors {
  private:
    int motorA1, motorA2, motorB1, motorB2;
    int pwmA, pwmB;

  public:
    Motors(int A1, int A2, int B1, int B2, int pwmA, int pwmB);
    void begin();
    void write(int leftSpeed, int rightSpeed);
};

#endif