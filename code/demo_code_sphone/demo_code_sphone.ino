//this is a demo code for the esp32 phone hardware


//tft library
#include <TFT_eSPI.h>
//the touch controller library
#include <XPT2046_Touchscreen.h>
// hardware serial for gsm and gps
#include <HardwareSerial.h>
//gyroscope mpu6050
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
//proximity sensor apds9960
#include "Adafruit_APDS9960.h"
//gps module
#include <TinyGPSPlus.h>


//pin definitions
#define lcd_backlight 26
#define flash_light 27
#define vibrator 14
#define sd_cs 12
#define pw_key 35
#define charge_pin 34
#define silence_Sw 39
#define gsm_pwr_key 25
#define buzzer 13
#define touch_cs 15
#define ROTATION 0


bool pentouch = false;
bool flash = false;
bool vibrate = false;
bool buzz = false;


//touch and display objects
TFT_eSPI tft = TFT_eSPI();
XPT2046_Touchscreen ts(touch_cs);

//gsm object at hardware serial port 1
HardwareSerial Gsm(1);
//gps object at hardware serial port 2
HardwareSerial Gps(2);

//gyroscope object
Adafruit_MPU6050 mpu;
//proximity object
Adafruit_APDS9960 apds;

// The TinyGPSPlus object
TinyGPSPlus gps;

void setup() {
  //make all pins outputs or inputs and set if any needs
  pinMode(lcd_backlight, OUTPUT);
  digitalWrite(lcd_backlight, HIGH);

  pinMode(sd_cs, OUTPUT);
  digitalWrite(sd_cs, HIGH);


  pinMode(pw_key, INPUT);
  pinMode(charge_pin, INPUT);
  pinMode(silence_Sw, INPUT);
  pinMode(flash_light, OUTPUT);
  pinMode(vibrator, OUTPUT);
  pinMode(buzzer, OUTPUT);

  pinMode(gsm_pwr_key, OUTPUT);

  pinMode(touch_cs, OUTPUT);

  //run serial port of esp32
  Serial.begin(115200);
  //start tft lcd and touch and set rotation
  tft.begin();
  tft.setRotation(ROTATION);
  ts.begin();
  ts.setRotation(2);
  tft.setTextSize(2);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.setTextDatum(TC_DATUM);
  tft.drawString("HARDWARE DEMO", 240 / 2, 0);

  //start the gsm port
  Gsm.begin(9600, SERIAL_8N1, 32, 33);
  //start the gps port
  Gps.begin(9600, SERIAL_8N1, 16, 17);

  //seperator
  tft.fillRect(0, 17, 240, 3, TFT_WHITE);

  //static test (check all modules)
  tft.setTextDatum(TL_DATUM);
  //proximity
  if (!apds.begin()) {
    tft.drawString("Failed APDS9960 chip", 0, 25);
  }
  else tft.drawString("APDS9960 Found!", 0, 25);

  //seperator
  tft.fillRect(0, 41, 240, 2, TFT_WHITE);

  //gyroscope
  if (!mpu.begin()) {
    tft.drawString("Failed MPU6050 chip", 0, 45);
  }
  else tft.drawString("MPU6050 Found!", 0, 45);

  //seperator
  tft.fillRect(0, 61, 240, 2, TFT_WHITE);

  tft.drawString("GSM :", 0, 65);
  Gsm.print("AT");
  Gsm.write(0x0D);
  Gsm.write(0x0A);
  delay(400);
  if (!Gsm.available()) {
    digitalWrite(gsm_pwr_key, HIGH);
    delay(1000);
    digitalWrite(gsm_pwr_key, LOW);
  }
  while(Gsm.available()){
    Gsm.read();
  }
  Gsm.print("AT");
  Gsm.write(0x0D);
  Gsm.write(0x0A);
  delay(600);
  tft.setTextPadding(tft.textWidth("BAD"));
  if (Gsm.available()) {
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.drawString("OK", 80, 65);
  } else {
    tft.setTextColor(TFT_RED, TFT_BLACK);
    tft.drawString("BAD", 80, 65);
  }
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.setTextPadding(0);


  //enable the proximity sensor
  apds.enableProximity(true);

  delay(2000);
  tft.fillRect(0, 20, 240, 300, TFT_BLACK);

  tft.setTextDatum(TL_DATUM);
  tft.drawString("PROX: ", 0, 25);
  //seperator
  tft.fillRect(0, 41, 240, 2, TFT_WHITE);
  tft.drawString("GYRO: ", 0, 45);
  tft.drawString("X: ", 0, 65);
  tft.drawString("Y: ", 0, 85);
  tft.drawString("Z: ", 0, 105);
  tft.drawString("TEMP: ", 0, 125);
  //seperator
  tft.fillRect(0, 141, 240, 2, TFT_WHITE);
  tft.drawString("GPS: ", 0, 145);
  tft.drawString("Lat: ", 0, 165);
  tft.drawString("Lon: ", 0, 185);
  //seperator
  tft.fillRect(0, 201, 240, 2, TFT_WHITE);
  tft.drawString("Silence: ", 0, 205);
  //seperator
  tft.fillRect(0, 221, 240, 2, TFT_WHITE);
  tft.drawString("Pwr_key: ", 0, 225);
  //seperator
  tft.fillRect(0, 241, 240, 2, TFT_WHITE);
  tft.drawString("Charge: ", 0, 245);
  //seperator
  tft.fillRect(0, 261, 240, 2, TFT_WHITE);
  tft.drawString("Flash: ", 0, 265);
  tft.fillRect(110, 265, 14, 14, TFT_GOLD);
  //seperator
  tft.fillRect(0, 281, 240, 2, TFT_WHITE);
  tft.drawString("Vibrator: ", 0, 285);
  tft.fillRect(110, 285, 14, 14, TFT_GOLD);
  //seperator
  tft.fillRect(0, 301, 240, 2, TFT_WHITE);
  tft.drawString("Buzzer: ", 0, 305);
  tft.fillRect(110, 305, 14, 14, TFT_GOLD);

  Serial.println(tft.fontHeight());
  Serial.println(tft.textWidth("Silence: "));






}

void loop() {
  //get the reading from the proximity sensor
  tft.setTextPadding(tft.textWidth("255"));
  tft.drawNumber(apds.readProximity(), 75, 25);
  tft.setTextPadding(0);

  //get the readings from the gyroscope
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  tft.setTextPadding(tft.textWidth("-99.99"));
  tft.drawFloat(a.acceleration.x, 2, 40, 65);
  tft.drawFloat(a.acceleration.y, 2, 40, 85);
  tft.drawFloat(a.acceleration.z, 2, 40, 105);
  tft.drawFloat(temp.temperature, 2, 75, 125);
  tft.setTextPadding(0);
  //get data from gps(must be outside to work)
  while (Gps.available() > 0) {
    if (gps.encode(Gps.read())) {
      if (gps.location.isValid())
      {
        tft.setTextPadding(tft.textWidth("99.999999"));
        tft.drawFloat(gps.location.lat(), 6, 60, 165);
        tft.drawFloat(gps.location.lng(), 6, 60, 185);
        tft.setTextPadding(0);
      }
    }
  }
  //get data from inputs
  //Silence switch
  tft.setTextPadding(tft.textWidth("OFF"));
  if (digitalRead(silence_Sw)) {
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.drawString("ON", 110, 205);
  }
  else {
    tft.setTextColor(TFT_RED, TFT_BLACK);
    tft.drawString("OFF", 110, 205);
  }
  tft.setTextPadding(0);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  //power key
  tft.setTextPadding(tft.textWidth("9"));
  if (!digitalRead(pw_key)) {
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.drawString("1", 110, 225);
  }
  else {
    tft.setTextColor(TFT_RED, TFT_BLACK);
    tft.drawString("0", 110, 225);
  }
  tft.setTextPadding(0);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  //charge
  tft.setTextPadding(tft.textWidth("YES"));
  if (digitalRead(charge_pin)) {
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.drawString("YES", 110, 245);
  }
  else {
    tft.setTextColor(TFT_RED, TFT_BLACK);
    tft.drawString("NO", 110, 245);
  }
  tft.setTextPadding(0);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);

  if (ts.touched() && (!pentouch)) {
    tft.setTextPadding(tft.textWidth("OFF"));
    TS_Point p = ts.getPoint();
    if (p.x > 1900 && p.x < 2200 && p.y > 3100 && p.y < 3300 ) {
      tft.setTextColor(TFT_GREEN, TFT_BLACK);
      digitalWrite(flash_light, HIGH);
      tft.drawString("ON", 160, 265);
      flash = true;
      pentouch = true;
    }
    if (p.x > 1900 && p.x < 2200 && p.y > 3360 && p.y < 3500 ) {
      tft.setTextColor(TFT_GREEN, TFT_BLACK);
      digitalWrite(vibrator, HIGH);
      tft.drawString("ON", 160, 285);
      vibrate = true;
      pentouch = true;
    }
    if (p.x > 1900 && p.x < 2200 && p.y > 3560 && p.y < 3700 ) {
      tft.setTextColor(TFT_GREEN, TFT_BLACK);
      digitalWrite(buzzer, HIGH);
      tft.drawString("ON", 160, 305);
      buzz = true;
      pentouch = true;
    }

  }
  else if (!ts.touched()) {
    pentouch = false;
    tft.setTextColor(TFT_RED, TFT_BLACK);
    if (flash) {
      flash = false;
      digitalWrite(flash_light, LOW);
      tft.drawString("OFF", 160, 265);
    }
    if (vibrate) {
      vibrate = false;
      digitalWrite(vibrator, LOW);
      tft.drawString("OFF", 160, 285);
    }
    if (buzz) {
      buzz = false;
      digitalWrite(buzzer, LOW);
      tft.drawString("OFF", 160, 305);
    }
    tft.setTextPadding(0);
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  }

  delay(250);
}
