#include "Accelerometer.h"

#include "../Settings.h"
#if IS_CENTRAL
	#include <Arduino_LSM9DS1.h>

#elif !IS_CENTRAL
  #include <Arduino_BMI270_BMM150.h>

#endif

static unsigned long last = 0;

bool beginIMU(){
  if (!IMU.begin()) {
    Serial.println("IMU failed");
    return false;
  }
  return true;
}

bool isShakeDetected(int interval, int shakeMagnitude){
  if ((millis() - last) < interval || !IMU.accelerationAvailable()) return false;
  last = millis();

  float x, y, z;
  IMU.readAcceleration(x, y, z);
  float magnitude = sqrt(x * x + y * y + z * z);

  return magnitude > shakeMagnitude;
}