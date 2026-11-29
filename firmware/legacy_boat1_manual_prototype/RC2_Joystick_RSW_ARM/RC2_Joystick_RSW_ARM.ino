/*
 * I.D.R.A.K. / Inherited Boat 1 — MANUAL PROTOTYPE ONLY.
 *
 * Purpose: manual commissioning of inherited propulsion hardware and proof of
 * differential-thrust control. The RC transmitter is NOT part of the intended
 * final I.D.R.A.K. autonomous architecture.
 *
 * Final project operation is autonomous. Manual RC is retained solely as a
 * test/proof-of-concept interface for inherited hardware.
 *
 * Inherited Boat 1 RC2 joystick transmitter, ESP32 Arduino 2.0.17.
 * Temporary one-stick RC2 TX while the physical right joystick is faulty.
 * Boots disarmed. Center the physical left stick on power-up.
 * Release the left stick button after boot, then hold it 2s at neutral to arm.
 * Receiver has radio-loss emergency stop; arm state resets on every reboot.
 */
#include <Arduino.h>
#include <SPI.h>
#include <RF24.h>
#include "protocol.h"
using namespace Boat1Radio;
constexpr uint8_t PIN_THROTTLE=34,PIN_STEER=35;
constexpr uint8_t PIN_ARM_BUTTON=27;
constexpr uint8_t RADIO_CE=4,RADIO_CSN=5,RADIO_SCK=18,RADIO_MISO=19,RADIO_MOSI=23;
constexpr bool REVERSE_THROTTLE=false,REVERSE_STEER=false;
constexpr int ADC_DEADZONE=145,NEUTRAL_MAX=100;
constexpr uint32_t TX_PERIOD=50,ARM_HOLD=2000;
constexpr uint8_t MAX_FAILS=5;
RF24 radio(RADIO_CE,RADIO_CSN);
uint16_t seq=0,armEpoch=0;
bool armed=false,held=false,toggleHandled=false,radioReady=false;
bool calibrationOk=true,armButtonReleasedAfterBoot=false;
uint32_t armButtonDownAt=0,lastTx=0,lastPrint=0;
uint8_t failed=0;
constexpr uint8_t CONTROL_PINS[]={PIN_THROTTLE,PIN_STEER};
constexpr size_t CONTROL_AXIS_COUNT=sizeof(CONTROL_PINS)/sizeof(CONTROL_PINS[0]);
int centers[CONTROL_AXIS_COUNT]={2048,2048};
int readAvg(uint8_t pin){uint32_t s=0;for(int i=0;i<8;i++)s+=analogRead(pin);return int(s/8);}
void calibrate(){
  Serial.println("CENTER AND RELEASE THE LEFT JOYSTICK FOR 2 SECONDS");
  int64_t sums[CONTROL_AXIS_COUNT]={};
  for(int j=0;j<100;j++){
    for(size_t axis=0;axis<CONTROL_AXIS_COUNT;axis++)sums[axis]+=readAvg(CONTROL_PINS[axis]);
    delay(20);
  }
  for(size_t k=0;k<CONTROL_AXIS_COUNT;k++){
    centers[k]=int(sums[k]/100);
    Serial.printf("ADC center GPIO%u = %d\n",unsigned(CONTROL_PINS[k]),centers[k]);
    if(centers[k]<450||centers[k]>3645){
      Serial.printf("WARNING GPIO%u midpoint near ADC rail; check wiring\n",unsigned(CONTROL_PINS[k]));
      calibrationOk=false;
    }
  }
}
int16_t readAxis(uint8_t pin,int center,bool invert){
  int raw=readAvg(pin),d=raw-center;
  if(abs(d)<ADC_DEADZONE)return 0;
  int range=d>=0?(4095-center):center;
  if(range<450)return 0;
  int value=d*1000/range;
  // A position accepted as neutral for arming must also send a zero command.
  if(abs(value)<=NEUTRAL_MAX)return 0;
  if(invert)value=-value;
  return int16_t(constrain(value,-1000,1000));
}
void updateArming(int16_t throttle,int16_t steering){
  if(digitalRead(PIN_ARM_BUTTON)==HIGH){
    armButtonReleasedAfterBoot=true;held=false;toggleHandled=false;return;
  }
  if(!held){held=true;armButtonDownAt=millis();toggleHandled=false;}
  if(!toggleHandled && millis()-armButtonDownAt>=ARM_HOLD){
    toggleHandled=true;
    if(!calibrationOk || !armButtonReleasedAfterBoot){
      Serial.println("ARM DENIED: left-stick calibration invalid or arm button not released since boot");return;
    }
    if(abs(throttle)>NEUTRAL_MAX||abs(steering)>NEUTRAL_MAX){
      Serial.println("ARM DENIED: CENTER LEFT STICK");return;
    }
    armed=!armed;if(armed)++armEpoch;
    Serial.printf("RC2 %s epoch=%u\n",armed?"ARMED":"DISARMED",armEpoch);
  }
}
void setup(){
  Serial.begin(115200);
  pinMode(PIN_ARM_BUTTON,INPUT_PULLUP);
  analogReadResolution(12);
  for(uint8_t pin:CONTROL_PINS)analogSetPinAttenuation(pin,ADC_11db);
  calibrate();
  SPI.begin(RADIO_SCK,RADIO_MISO,RADIO_MOSI,RADIO_CSN);
  if(!radio.begin()||!radio.isChipConnected()){
    // Safe diagnostic fallback: read all joystick channels; NEVER arm or transmit.
    Serial.println("NRF24 NOT DETECTED - SAFE JOYSTICK-ONLY MODE, NO RADIO TX");
    radioReady=false;
    return;
  }
  radioReady=true;
  radio.setChannel(CHANNEL);radio.setDataRate(RF24_250KBPS);
  radio.setPALevel(RF24_PA_LOW);
  radio.setRetries(5,5);radio.setAutoAck(true);
  radio.setPayloadSize(sizeof(Command));radio.openWritingPipe(ADDRESS);
  radio.stopListening();
  Serial.printf("RC2 LEFT ONLY READY DISARMED calOK=%d: release LEFT button then hold 2s centered to arm\n",calibrationOk);
}
void loop(){
  int16_t throttle=readAxis(PIN_THROTTLE,centers[0],REVERSE_THROTTLE);
  int16_t steer=readAxis(PIN_STEER,centers[1],REVERSE_STEER);
  if(!radioReady){
    if(millis()-lastPrint>500){
      lastPrint=millis();
      Serial.printf("LEFT STICK TEST throttle=%d steer=%d raw=[%d,%d] armButton=%d | NO TX\n",
        throttle,steer,readAvg(PIN_THROTTLE),readAvg(PIN_STEER),digitalRead(PIN_ARM_BUTTON));
    }
    delay(20);
    return;
  }
  updateArming(throttle,steer);
  if(millis()-lastTx<TX_PERIOD)return;
  lastTx=millis();
  Command c={};
  c.magic=MAGIC;c.version=VERSION;c.sequence=++seq;c.armEpoch=armEpoch;
  c.flags=armed?FLAG_ARMED:0;
  c.throttle=armed?throttle:0;c.steer=armed?steer:0;
  seal(c);
  bool ack=radio.write(&c,sizeof(c));
  if(ack)failed=0;
  else if(failed<255)failed++;
  if(failed>=MAX_FAILS&&armed){armed=false;Serial.println("LINK LOST, RC2 DISARMED");}
  if(millis()-lastPrint>400){
    lastPrint=millis();
    Serial.printf("RC2 LEFT ONLY seq=%u armed=%d throttle=%d steer=%d ACK=%d missed=%u raw=[%d,%d] armButton=%d calOK=%d releasedOK=%d\n",
      c.sequence,armed,throttle,steer,ack,failed,
      readAvg(PIN_THROTTLE),readAvg(PIN_STEER),
      digitalRead(PIN_ARM_BUTTON),calibrationOk,armButtonReleasedAfterBoot);
  }
}