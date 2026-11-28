#ifndef ACCELEROMETER_H
#define ACCELEROMETER_H

#include <Arduino.h>

    bool beginIMU();
    void readAcceleration();
    bool updateIMU(int interval, int shakeMagnitude);

#endif