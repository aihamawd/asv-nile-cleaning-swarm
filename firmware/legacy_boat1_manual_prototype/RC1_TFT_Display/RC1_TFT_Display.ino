/*
 * I.D.R.A.K. / Inherited Boat 1 — MANUAL PROTOTYPE / COMMISSIONING AID ONLY.
 *
 * This TFT sketch exists only to exercise the inherited handheld display and
 * camera-preview path during prototype testing. It is NOT part of the final
 * autonomous ASV architecture.
 *
 * Inherited Boat 1 RC1 ESP32 camera preview display.
 * Assumed ST7735 160x128 TFT; select DISPLAY_ILI9341 for other panel.
 * Touch inputs intentionally disabled (pinout not verified).
 */
#ifndef DISPLAY_ILI9341
#define DISPLAY_ILI9341 0
#endif
#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <SPI.h>
#include <TJpg_Decoder.h>
#if DISPLAY_ILI9341
#include <Adafruit_ILI9341.h>
Adafruit_ILI9341 screen(15,2,4);
#else
#include <Adafruit_ST7735.h>
Adafruit_ST7735 screen(15,2,4);
#endif
constexpr int TFT_SCK=18,TFT_MISO=19,TFT_MOSI=23,TFT_CS=15;
constexpr int TOUCH_CS=13;
constexpr size_t JPG_MAX=65536;
constexpr uint32_t PERIOD_MS=750;
const char* WIFI_SSID="ASV_CAM_1";
const char* WIFI_PASS="asvCamera1234";
const char* CAMERA_URL="http://192.168.4.1/jpg";
uint8_t* jpg=nullptr;
bool previewVisible=false;
uint32_t lastDownload=0,lastConnect=0;
bool drawBlock(int16_t x,int16_t y,uint16_t w,uint16_t h,uint16_t* p){
  if(x>=screen.width() || y>=screen.height())return false;
  screen.drawRGBBitmap(x,y,p,w,h);
  return true;
}
void msg(const char* s){
  screen.fillRect(0,0,screen.width(),8,0);
  screen.setCursor(1,0);screen.setTextSize(1);
  screen.setTextColor(0xffff,0);
  screen.print(s);Serial.println(s);
}
void previewError(const char* text){
  screen.fillScreen(0);
  previewVisible=false;
  msg(text);
}
void setup(){
  Serial.begin(115200);
  pinMode(TOUCH_CS,OUTPUT);digitalWrite(TOUCH_CS,HIGH);
  SPI.begin(TFT_SCK,TFT_MISO,TFT_MOSI,TFT_CS);
#if DISPLAY_ILI9341
  screen.begin();
#else
  screen.initR(INITR_BLACKTAB);
#endif
  screen.setRotation(1);screen.fillScreen(0);
  msg("Camera monitor RC1");
  TJpgDec.setCallback(drawBlock);
  TJpgDec.setSwapBytes(false);
#if DISPLAY_ILI9341
  TJpgDec.setJpgScale(1);
#else
  TJpgDec.setJpgScale(2);
#endif
  jpg=(uint8_t*)malloc(JPG_MAX);
  if(!jpg){msg("FATAL: insufficient RAM");while(true)delay(1000);}
  WiFi.mode(WIFI_STA);WiFi.setSleep(false);
  lastConnect=millis()-3000;
}
void loop(){
  if(WiFi.status()!=WL_CONNECTED){
    if(previewVisible)previewError("Camera offline");
    if(millis()-lastConnect>3000){
      lastConnect=millis();
      WiFi.disconnect();
      WiFi.begin(WIFI_SSID,WIFI_PASS);
      msg("Joining camera");
    }
    delay(40);return;
  }
  if(millis()-lastDownload<PERIOD_MS)return;
  lastDownload=millis();
  HTTPClient http;http.setTimeout(2500);
  if(!http.begin(CAMERA_URL)){previewError("HTTP init error");return;}
  int status=http.GET();
  int n=http.getSize();
  if(status==HTTP_CODE_OK && n>0 && n<=int(JPG_MAX)){
    WiFiClient& stream=http.getStream();
    size_t count=stream.readBytes(jpg,size_t(n));
    if(count==size_t(n)){
      uint16_t width=0,height=0;
      JRESULT result=TJpgDec.getJpgSize(&width,&height,jpg,count);
      if(result!=JDR_OK || width!=320 || height!=240){
        previewError("Invalid camera JPEG");
        http.end();return;
      }
#if DISPLAY_ILI9341
      result=TJpgDec.drawJpg(0,0,jpg,count);
#else
      result=TJpgDec.drawJpg(0,8,jpg,count);
#endif
      if(result==JDR_OK){
        previewVisible=true;
        msg("Camera preview");
        static uint32_t frames=0;
        if(++frames%10==0)Serial.printf("Decoded %lu frames\n",(unsigned long)frames);
      } else {
        Serial.printf("JPEG decode failed result=%d\n",int(result));
        previewError("JPEG decode error");
      }
    } else previewError("JPEG incomplete");
  } else {
    Serial.printf("camera HTTP status=%d length=%d\n",status,n);
    previewError("Camera unreachable");
  }
  http.end();
}