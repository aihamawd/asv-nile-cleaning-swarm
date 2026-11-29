/*
 * I.D.R.A.K. / Inherited Boat 1 — MANUAL PROTOTYPE ONLY.
 *
 * Purpose: commissioning inherited hardware and proving differential-thrust
 * propulsion, radio control, arming and failsafe behaviour.
 *
 * THIS IS NOT THE FINAL I.D.R.A.K. CONTROL ARCHITECTURE.
 * The project target is autonomous operation using the Linux SBC + ROS 2
 * autonomy layer and an STM32/autopilot-class real-time controller.
 * RC operation is retained only as a manual proof-of-concept/test interface.
 *
 * Inherited Boat 1 receiver (ESP32 Arduino core 2.0.17).
 * Cytron MDD10A Rev2, NRF24 + two brushed motor outputs.
 * NORMAL OPERATING FIRMWARE; physical fused supply and emergency stop required.
 * Motors enabled, soft-start and failsafe keep outputs neutral unless deliberately armed.
 * NOT AUTHORIZATION FOR FIRST FULL-POWER MOTION WITHOUT PROTECTED TEST STAND.
 */
#include <Arduino.h>
#include <SPI.h>
#include <RF24.h>
#include <esp_arduino_version.h>
#include "protocol.h"
using namespace Boat1Radio;
#define MOTOR_OUTPUTS_ENABLED 1
constexpr uint8_t PIN_PWM1=25,PIN_DIR1=26,PIN_PWM2=27,PIN_DIR2=14;
constexpr uint8_t RADIO_CE=4,RADIO_CSN=5,RADIO_SCK=18,RADIO_MISO=19,RADIO_MOSI=23;
constexpr uint8_t PWM_CH_1=0,PWM_CH_2=1,PWM_LIMIT=255,PWM_STEP=4;
constexpr uint32_t RX_TIMEOUT_MS=300,MOTOR_PERIOD_MS=20,DIR_DEADTIME_MS=100;
constexpr bool INVERT_MOTOR1=false,INVERT_MOTOR2=false;
RF24 radio(RADIO_CE,RADIO_CSN);
bool armed=false,observedDisarmed=false,haveSeq=false;
uint16_t lastSeq=0,lastArmEpoch=0;
uint32_t lastRxMs=0,lastMotorMs=0,lastPrint=0;
int16_t thr=0,steer=0;
struct Motor {uint8_t pwm,dir,channel,duty;int8_t direction;uint32_t zeroAt;bool inverted;};

// ESP32 Arduino 2.x addresses LEDC by channel; 3.x addresses by pin or channel
// through new ledcAttachChannel()/ledcWriteChannel() calls.
static inline void motorDuty(uint8_t channel, uint8_t duty) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWriteChannel(channel, duty);
#else
  ledcWrite(channel, duty);
#endif
}
static bool setupMotorPwm() {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  return ledcAttachChannel(PIN_PWM1, 16000, 8, PWM_CH_1) &&
         ledcAttachChannel(PIN_PWM2, 16000, 8, PWM_CH_2);
#else
  ledcSetup(PWM_CH_1, 16000, 8);
  ledcSetup(PWM_CH_2, 16000, 8);
  ledcAttachPin(PIN_PWM1, PWM_CH_1);
  ledcAttachPin(PIN_PWM2, PWM_CH_2);
  return true;
#endif
}
Motor left={PIN_PWM1,PIN_DIR1,PWM_CH_1,0,1,0,INVERT_MOTOR1};
Motor right={PIN_PWM2,PIN_DIR2,PWM_CH_2,0,1,0,INVERT_MOTOR2};
void emergencyNeutral(){
  thr=0;steer=0;left.duty=right.duty=0;
  motorDuty(PWM_CH_1,0);motorDuty(PWM_CH_2,0);
}
void disarm(){armed=false;emergencyNeutral();}
bool newSeq(uint16_t a,uint16_t b){uint16_t d=uint16_t(a-b);return d>0 && d<32768;}
void accept(const Command& c){
  if(!valid(c))return;
  const uint32_t now=millis();
  if(!(c.flags&FLAG_ARMED)){
    disarm();observedDisarmed=true;haveSeq=true;lastSeq=c.sequence;lastRxMs=now;
    return;
  }
  if(haveSeq&&!newSeq(c.sequence,lastSeq))return;
  haveSeq=true;lastSeq=c.sequence;lastRxMs=now;
  if(!armed){
    if(!observedDisarmed || c.armEpoch==lastArmEpoch || abs(c.throttle)>100 || abs(c.steer)>100)return;
    armed=true;lastArmEpoch=c.armEpoch;
    Serial.printf("RX ARMED OPERATIONAL epoch=%u\n",lastArmEpoch);
  }
  if(c.armEpoch!=lastArmEpoch){disarm();observedDisarmed=false;return;}
  thr=c.throttle;steer=c.steer;
}
void motorUpdate(Motor &m,int16_t command){
  if(m.inverted)command=-command;
  uint32_t now=millis();
  int8_t dir=(command>=0)?1:-1;
  uint8_t duty=uint8_t(constrain(abs(int(command))*PWM_LIMIT/1000,0,int(PWM_LIMIT)));
  if(!MOTOR_OUTPUTS_ENABLED || !armed || duty==0){
    m.duty=0;motorDuty(m.channel,0);m.zeroAt=now;return;
  }
  if(dir!=m.direction){
    if(m.duty){
      m.duty=(m.duty>PWM_STEP)?m.duty-PWM_STEP:0;
      motorDuty(m.channel,m.duty);
      if(!m.duty)m.zeroAt=now;
      return;
    }
    motorDuty(m.channel,0);
    if(now-m.zeroAt<DIR_DEADTIME_MS)return;
    m.direction=dir;digitalWrite(m.dir,dir>0?HIGH:LOW);
  }
  if(m.duty<duty)m.duty=uint8_t(min(int(duty),int(m.duty)+PWM_STEP));
  else if(m.duty>duty)m.duty=uint8_t(max(int(duty),int(m.duty)-PWM_STEP));
  motorDuty(m.channel,m.duty);
}
void setup(){
  Serial.begin(115200);
  pinMode(PIN_DIR1,OUTPUT);pinMode(PIN_DIR2,OUTPUT);
  digitalWrite(PIN_DIR1,HIGH);digitalWrite(PIN_DIR2,HIGH);
  if (!setupMotorPwm()) {
    Serial.println("FATAL LEDC setup failed; keep motor supply disconnected.");
    while (true) delay(1000);
  }
  emergencyNeutral();
  SPI.begin(RADIO_SCK,RADIO_MISO,RADIO_MOSI,RADIO_CSN);
  if(!radio.begin()||!radio.isChipConnected()){
    Serial.println("FATAL NRF24 missing. Motor PWM remains ZERO.");
    while(true){emergencyNeutral();delay(1000);}
  }
  radio.setChannel(CHANNEL);
  radio.setDataRate(RF24_250KBPS);radio.setPALevel(RF24_PA_LOW);
  radio.setAutoAck(true);radio.setPayloadSize(sizeof(Command));
  radio.openReadingPipe(1,ADDRESS);radio.startListening();
  Serial.printf("BOAT OPERATIONAL: outputs enabled=%d, max PWM=255/255, radio failsafe=%lums; START DISARMED\n",MOTOR_OUTPUTS_ENABLED,(unsigned long)RX_TIMEOUT_MS);
}
void loop(){
  uint8_t count=0;
  while(radio.available()&&count++<8){Command c={};radio.read(&c,sizeof(c));accept(c);}
  if(millis()-lastRxMs>RX_TIMEOUT_MS){
    if(armed)Serial.println("RADIO LOST => DISARM");
    disarm();observedDisarmed=false;haveSeq=false;
  }
  if(millis()-lastMotorMs>=MOTOR_PERIOD_MS){
    lastMotorMs=millis();
    int16_t cmdL=constrain(int(thr)+int(steer),-1000,1000);
    int16_t cmdR=constrain(int(thr)-int(steer),-1000,1000);
    motorUpdate(left,cmdL);motorUpdate(right,cmdR);
  }
  if(millis()-lastPrint>500){
    lastPrint=millis();
    Serial.printf("RX armed=%d age=%lums throttle=%d steer=%d PWM1=%u PWM2=%u outputs=%d\n",
    armed,(unsigned long)(millis()-lastRxMs),thr,steer,left.duty,right.duty,MOTOR_OUTPUTS_ENABLED);
  }
}