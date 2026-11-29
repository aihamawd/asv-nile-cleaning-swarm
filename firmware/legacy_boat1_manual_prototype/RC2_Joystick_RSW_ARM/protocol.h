#pragma once
#include <Arduino.h>
#include <stddef.h>
namespace Boat1Radio {
constexpr uint32_t MAGIC=0x31415356UL;
constexpr uint8_t VERSION=1, CHANNEL=80, FLAG_ARMED=1;
const uint8_t ADDRESS[6]={'B','O','A','T','1',0};
struct __attribute__((packed)) Command {
  uint32_t magic;
  uint16_t sequence;
  uint16_t armEpoch;
  int16_t throttle;
  int16_t steer;
  uint8_t flags;
  uint8_t version;
  uint16_t crc;
};
static_assert(sizeof(Command)==16, "Protocol must fit 16 bytes");
inline uint16_t crc16(const uint8_t* p,size_t n){
  uint16_t c=0xFFFF;
  for(size_t i=0;i<n;++i){
    c ^= uint16_t(p[i])<<8;
    for(uint8_t j=0;j<8;++j)c=(c&0x8000)?uint16_t((c<<1)^0x1021):uint16_t(c<<1);
  }
  return c;
}
inline void seal(Command& c){c.crc=crc16((const uint8_t*)&c,offsetof(Command,crc));}
inline bool valid(const Command& c){
  return c.magic==MAGIC && c.version==VERSION && c.throttle>=-1000 && c.throttle<=1000 &&
  c.steer>=-1000 && c.steer<=1000 && !(c.flags & ~FLAG_ARMED) &&
  c.crc==crc16((const uint8_t*)&c,offsetof(Command,crc));
}
}