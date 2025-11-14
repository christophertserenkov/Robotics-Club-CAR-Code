#include <Wire.h>
#include "Sensors.h"
#include "Motors.h"

#define DEBUG true

// PID Constants
const int KP = 4;
const int KD = 4;
const int KI = 1;

// PID variables
int previousError = 0;
int sumError = 0;

// What error does sum reset
int OKerror = 10;

// What distance from front sensor will the robot start to turn away
const int frontError = 65;

// Create sensors and motors classes
Sensors sensors(12, 11, 10);
Motors motors(21, 22, 20, 19, 23, 18);

// I2C pins
#define SDA 6
#define SCL 7

void setup() {
  Serial.begin(9600);
  Wire.begin(SDA, SCL);

  // Initialize sensors and motors
  sensors.begin();
  motors.begin();
}

void loop() {
  // Read sensor data and check for timout
  SensorData data = sensors.read();
  if (data.leftTimeout || data.centerTimeout || data.rightTimeout) {
    Serial.println("Sensor read error!");
    return;
  }
  
  // Calculate error
  int error = data.left - data.right;

  // ----------------------------------------
  // Obstacle Avoidance Logic
  // ----------------------------------------
  int front = data.center;

  if (front < frontError) {

    int turnFactor = error;  // left - right

    // Sharp turn for obsticle avoidance
    if (front < 30) {
      if (turnFactor > 0) {
        // Turn Right
        motors.write(200, -150);
      } else if (turnFactor < 0) {
        // Turn Left
        motors.write(-150, 200);
      } else {
        // Back up
        motors.write(-100, -100);
        delay(800);
      }
      delay(800);
    } else {
      // Smooth out turn factor, constrain and write to motors
      turnFactor /= 2; 
      int leftSpeed = constrain(150 - turnFactor, 0, 255);
      int rightSpeed = constrain(150 + turnFactor, 0, 255);
      motors.write(leftSpeed, rightSpeed);
    }

    // Debug Printing
    if (DEBUG) {
      Serial.print("Obstacle detected! Front: ");
      Serial.println(front);
    }

    return;
  }

  // ----------------------------------------
  // PID Control
  // ----------------------------------------

  // Calculate Derivative
  int derivative = error - previousError;
  previousError = error;

  // Calculate Integral and reset if error tolerable
  if (abs(error) < OKerror) {
    sumError = 0;
  } else {
    sumError += error;
    sumError = constrain(sumError, -200, 200); // prevent overflow
  }

  // Calculate correction
  int correction = error * KP + derivative * KD + sumError * KI * 0;

  //Constrain correction and write to motors
  int leftSpeed = constrain(255 - correction, 0, 255);
  int rightSpeed = constrain(255 + correction, 0, 255);
  motors.write(leftSpeed, rightSpeed);

  // Print debug values
  if (DEBUG) {
    Serial.print("Error: "); Serial.print(error);
    Serial.print("  Front: "); Serial.print(front);
    Serial.print("  P: "); Serial.print(error * KP);
    Serial.print("  D: "); Serial.print(derivative * KD);
    Serial.print("  I: "); Serial.println(sumError * KI);
  }

  delay(100);
}
