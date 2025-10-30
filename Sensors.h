#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>
#include <Wire.h>
#include <VL53L1X.h>

struct SensorData {
    int left;
    int center;
    int right;
    bool leftTimeout;
    bool centerTimeout;
    bool rightTimeout;
};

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

    bool begin();

    SensorData read();
};

#endif
