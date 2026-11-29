/*
 * I.D.R.A.K. / Inherited Boat 1 — MANUAL PROTOTYPE / COMMISSIONING AID ONLY.
 *
 * This ESP32-CAM sketch was used to verify the inherited camera hardware and
 * provide a simple Wi-Fi JPEG preview during manual prototype testing.
 * It is NOT the final project perception stack. Final perception belongs on
 * the Linux SBC/ROS 2 autonomy system.
 *
 * Inherited Boat 1 ESP32-CAM, Wi-Fi-only jpeg preview.
 * Assumes AI Thinker ESP32-CAM OV2640; power from regulated 5V.
 * ESP32 Arduino core 2.0.17.
 */
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "esp_camera.h"
const char* WIFI_SSID="ASV_CAM_1";
const char* WIFI_PASS="asvCamera1234"; // test password, change before field use
WebServer server(80);
void sendJpeg(){
  camera_fb_t* fb=esp_camera_fb_get();
  if(!fb){server.send(503,"text/plain","Camera capture failed");return;}
  if(fb->format!=PIXFORMAT_JPEG){esp_camera_fb_return(fb);server.send(500,"text/plain","Not a JPEG");return;}
  server.sendHeader("Cache-Control","no-cache,no-store");
  server.setContentLength(fb->len);server.send(200,"image/jpeg","");
  WiFiClient client=server.client();
  size_t off=0;
  while(off<fb->len && client.connected()){
    size_t n=client.write(fb->buf+off,fb->len-off);
    if(n==0)break;
    off+=n;
  }
  esp_camera_fb_return(fb);
}
void setup(){
  Serial.begin(115200);
  pinMode(4,OUTPUT);digitalWrite(4,LOW);
  camera_config_t c={};
  c.ledc_channel=LEDC_CHANNEL_0;c.ledc_timer=LEDC_TIMER_0;
  c.pin_d0=5;c.pin_d1=18;c.pin_d2=19;c.pin_d3=21;
  c.pin_d4=36;c.pin_d5=39;c.pin_d6=34;c.pin_d7=35;
  c.pin_xclk=0;c.pin_pclk=22;c.pin_vsync=25;c.pin_href=23;
  c.pin_sccb_sda=26;c.pin_sccb_scl=27;
  c.pin_pwdn=32;c.pin_reset=-1;c.xclk_freq_hz=20000000;
  c.pixel_format=PIXFORMAT_JPEG;
  c.frame_size=FRAMESIZE_QVGA;c.jpeg_quality=20;
  c.fb_count=psramFound()?2:1;
  c.fb_location=psramFound()?CAMERA_FB_IN_PSRAM:CAMERA_FB_IN_DRAM;
  c.grab_mode=psramFound()?CAMERA_GRAB_LATEST:CAMERA_GRAB_WHEN_EMPTY;
  esp_err_t err=esp_camera_init(&c);
  if(err!=ESP_OK){
    Serial.printf("FATAL camera init 0x%x; check board and power\n",err);
    while(true)delay(1000);
  }
  WiFi.mode(WIFI_AP);
  if(!WiFi.softAP(WIFI_SSID,WIFI_PASS,1,false,2)){
    Serial.println("FATAL Wi-Fi AP failed");while(true)delay(1000);
  }
  server.on("/",HTTP_GET,[]{
    server.send(200,"text/html","<html><meta name='viewport' content='width=device-width'><body><h2>ASV Boat 1 Camera</h2><img id='c' width='320'><script>setInterval(function(){document.getElementById('c').src='/jpg?t='+Date.now()},750)</script></body></html>");
  });
  server.on("/jpg",HTTP_GET,sendJpeg);
  server.on("/health",HTTP_GET,[]{server.send(200,"text/plain","OK");});
  server.begin();
  Serial.printf("Camera ready SSID=%s URL=http://%s/\n",WIFI_SSID,WiFi.softAPIP().toString().c_str());
}
void loop(){server.handleClient();delay(1);}