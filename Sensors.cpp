#include "Sensors.h"

Sensors::Sensors(int leftPin, int centerPin, int rightPin)
  : xshutLeft(leftPin), xshutCenter(centerPin), xshutRight(rightPin) {}


bool Sensors::begin() {
  // Set pinmode of shutdown pins to output
  pinMode(xshutLeft, OUTPUT);
  pinMode(xshutCenter, OUTPUT);
  pinMode(xshutRight, OUTPUT);


  // Turn off TOF sensors
  digitalWrite(xshutLeft, LOW);
  digitalWrite(xshutCenter, LOW);
  digitalWrite(xshutRight, LOW);
  delay(100);

  // Turn on left TOF sensor and change adress to 0x30
  digitalWrite(xshutLeft, HIGH);
  delay(100);

  leftTOF.init();
  leftTOF.setAddress(0x30);

  // Turn on center TOF sensor and change adress to 0x31
  digitalWrite(xshutCenter, HIGH);
  delay(100);

  midTOF.init();
  midTOF.setAddress(0x31);

  // Turn on right TOF sensor
  digitalWrite(xshutRight, HIGH);
  delay(100);
  rightTOF.init();

    // Set distance mode to short (<1.3m)
  leftTOF.setDistanceMode(VL53L1X::Short);
  midTOF.setDistanceMode(VL53L1X::Short);
  rightTOF.setDistanceMode(VL53L1X::Short);

  // Set timing budget (20000 to 50000)
  // Middle value for balance of accuracy and read speed
  leftTOF.setMeasurementTimingBudget(33000);
  midTOF.setMeasurementTimingBudget(33000);
  rightTOF.setMeasurementTimingBudget(33000);

  // Setting continuous read (every 30 ms)
  leftTOF.startContinuous(30);
  midTOF.startContinuous(30);
  rightTOF.startContinuous(30);

  return true;
}

SensorData Sensors::read() {
    SensorData readings;

    // Store sensor readings in readings struct
    readings.left = round(leftTOF.read() / 10);
    readings.center = round(midTOF.read() / 10);
    readings.right = round(rightTOF.read() / 10);

    // Store if there are any timeouts
    readings.leftTimeout = leftTOF.timeoutOccurred();
    readings.centerTimeout = midTOF.timeoutOccurred();
    readings.rightTimeout = rightTOF.timeoutOccurred();

    return readings;
}



