#include "src/shared/IMU/Accelerometer.h"
#include "src/shared/Display/Display.h"
#include "src/shared/State/LocalState.h"
#include "src/shared/MessageHandler/MessageHandler.h"
#include "src/shared/Settings.h"

#define SHAKE_G 3.0     // accel magnitude (g) that counts as a shake
#define IMU_MS 50 

void setup() {
  Serial.begin(9600);
  localState.playerId = 2;
  localState.imuReady = beginIMU();
  localState.displayReady = beginDisplay();
  Serial.println(localState.playerId);
}

const char* array[] = {"Question 1", "Question 2", "Question 3"};
void loop() {

  localState.startNewRound(localState.getRoundId() + 1);
  int count = localState.getRoundId();
  bool shake = updateIMU(IMU_MS, SHAKE_G);
  if (shake) {
    Serial.println("SHAKE DETECTED!");
  }
  displayQuestion(array[count%3]);
  delay(1000);

  if (Serial.available()) {
        uint8_t buffer[64];

        int length = Serial.readBytesUntil(
            '\n',
            buffer,
            sizeof(buffer)
        );

        onReceive(buffer, length);
    }

    delay(3000);

}
