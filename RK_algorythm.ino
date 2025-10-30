#include <Wire.h>
#include <Sensors.h>
#include <Motors.h>

const int KP = 4;
const int KD = 10;
const int KI = 10;

const int frontError = 50;

Sensors sensors(12, 11, 10);
Motors motors(21, 22, 20, 19, 23, 18);

// I2C pins
#define SDA 6
#define SCL 7

void setup() {
  // Initialize I2C
  Serial.begin(9600);
  Wire.begin(SDA, SCL);

  // Initialize sensors
  sensors.begin();

  // Initialize motors
  motors.begin();
}

void loop() {
  SensorData data = sensors.read();

  if (data.leftTimeout || data.centerTimeout || data.rightTimeout) {
    Serial.println("Sensor read error!");
    return;
  }

  float error = (data.left - data.right);
  int front = data.center;

  if (front < frontError) {
    int turnFactor = data.left - data.right;  // positive -> turn right, negative -> turn left

    // If obstacle is very close, reverse one wheel for sharper turn
    if (front < 20) {  // very close threshold
      if (turnFactor > 0) {
        // Turn sharply left: reverse right wheel
        motors.write(200, -150);
        delay(500);
      } else if (turnFactor < 0) {
        // Turn sharply right: reverse left wheel
        motors.write(-150, 200);
        delay(500);
      } else {
        // If perfectly centered, just reverse both wheels a little
        motors.write(-100, -100);
        delay(500);
      }
    } else {
      // Moderate turn if obstacle not extremely close
      int leftSpeed = constrain(150 - turnFactor, 0, 255);
      int rightSpeed = constrain(150 + turnFactor, 0, 255);
      motors.write(leftSpeed, rightSpeed);
    }

    Serial.print("Obstacle detected! Front: "); Serial.println(front);
    return; 
  }

  int P = error * KP;

  int leftSpeed = constrain(255 - P, 0, 255);
  int rightSpeed = constrain(255 + P, 0, 255);

  motors.write(leftSpeed, rightSpeed);

  Serial.print("Error: "); Serial.print(error);
  Serial.print("  Front: "); Serial.print(front);
  Serial.print("  P: "); Serial.println(P);

  delay(100);
}

