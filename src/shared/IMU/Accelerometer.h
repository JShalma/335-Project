#ifndef ACCELEROMETER_H
#define ACCELEROMETER_H

#include <Arduino.h>

    bool beginIMU();
    void readAcceleration();
    bool isShakeDetected(int interval, int shakeMagnitude);

#endif