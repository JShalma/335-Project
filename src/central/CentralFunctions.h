#ifndef CENTRAL_FUNCTIONS_H
#define CENTRAL_FUNCTIONS_H

#include "./CentralBLE.h"
#include <initializer_list>
#include <cstdint>


void debugShakeSync();
bool validateShakeSync();
bool validateRound();
template <typename Func>
bool sendPacket(std::initializer_list<std::uint8_t> packet, Func callback){
  // template <typename Func>
// bool sendPacket(std::initializer_list<std::uint8_t> packet, Func callback){
  if (bleObj.bleConnected()) {
    if (bleObj.bleWriteChunk(packet.begin(), packet.size())) {
        callback();
        return true;
    }
  }
  return false;
// }
}

#endif