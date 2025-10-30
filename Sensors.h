#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>
#include <Wire.h>
#include <VL53L1X.h>

// Create sensor data class with reading values and if there was a timeout for each sensor
struct SensorData {
    int left;
    int center;
    int right;
    bool leftTimeout;
    bool centerTimeout;
    bool rightTimeout;
};

// Sensors class
class Sensors {
  private:
    VL53L1X leftTOF;
    VL53L1X midTOF;
    VL53L1X rightTOF;

    int xshutLeft;
    int xshutCenter;
    int xshutRight;

  public:
    Sensors(int leftPin, int centerPin, int rightPin);

    // Initialize sensors
    bool begin();

    // Read data from sensors
    SensorData read();
};
