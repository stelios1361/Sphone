//tft library
#include <TFT_eSPI.h>

//for the screen
#define ROTATION 0
#define backlight 26


//sd card
#define sd_cs 12

// hardware serial for gsm and gps
#include <HardwareSerial.h>





#include "bat.h"
#include "background.h"
#include "weather.h"
#include "wifi_100.h"
#include "contacts.h"
#include "message.h"
#include "notes.h"
#include "phone.h"
#include "flash_light.h"


//touch and display objects
TFT_eSPI tft = TFT_eSPI();



//gsm object at hardware serial port 1
HardwareSerial Gsm(1);

//sprites
TFT_eSprite battery = TFT_eSprite(&tft);
TFT_eSprite signal_icon = TFT_eSprite(&tft);
TFT_eSprite call_icon = TFT_eSprite(&tft);
TFT_eSprite contacts_icon = TFT_eSprite(&tft);
TFT_eSprite messages_icon = TFT_eSprite(&tft);
TFT_eSprite notes_icon = TFT_eSprite(&tft);
TFT_eSprite flash_icon = TFT_eSprite(&tft);
TFT_eSprite carrier_time = TFT_eSprite(&tft);
TFT_eSprite time_big = TFT_eSprite(&tft);
TFT_eSprite date = TFT_eSprite(&tft);
TFT_eSprite weather = TFT_eSprite(&tft);
TFT_eSprite weather_info = TFT_eSprite(&tft);
TFT_eSprite notif = TFT_eSprite(&tft);
TFT_eSprite apps_grid = TFT_eSprite(&tft);
TFT_eSprite unlock_txt = TFT_eSprite(&tft);





//for parsing
String incomStr;
String FirstStr;
String SecondStr;
String ThirdStr;
String FourthStr;
String FifthStr;
String SixthStr;
int strcount;
char incomChar;
boolean flagz = false;


String getTime() {
  char tempchar;
  String tempstr;
  Gsm.print("AT+CCLK?");
  Gsm.write(0x0D);
  Gsm.write(0x0A);
  delay(180);
  while (Gsm.available()) {
    tempchar = Gsm.read();
    if (tempchar == 'O' | flagz) {
      flagz = true;
      if (tempchar == 'K') {
        Serial.println(Gsm.available());
        Gsm.read();
        Gsm.read();
        Serial.println(Gsm.available());
        Serial.println("im here!");
        flagz = false;
        break;
      }
    }
    tempstr += tempchar;
  }
  return tempstr.substring(tempstr.indexOf(",") + 1, tempstr.lastIndexOf(":"));
}


uint16_t bg[12000] = { 0 };
void drawTime() {
  tft.readRect(59, 59, 120, 32, bg);
  tft.fillRect(59, 59, 120, 32, TFT_BLACK);
  delay(2000);
  tft.pushRect(59,59,120,32,bg);
}


void setup() {
  //the sd_cs
  pinMode(sd_cs, OUTPUT);
  digitalWrite(sd_cs, HIGH);
  //start serial port
  Serial.begin(115200);
  //make the backlight allways on
  pinMode(backlight, OUTPUT);
  digitalWrite(backlight, HIGH);
  //start tft lcd and set rotation
  tft.begin();
  tft.setRotation(ROTATION);


  //start the gsm port
  Gsm.begin(9600, SERIAL_8N1, 32, 33);


  //push thebackground
  //tft.setSwapBytes(true);
  tft.pushImage(0, 0, 240, 320, splashImage);
  //tft.setSwapBytes(false);




  //-------TOP ROW-----//

  //top left some times carrier some times time
  carrier_time.createSprite(48, 16);
  carrier_time.setTextColor(TFT_WHITE, TFT_BLACK);
  carrier_time.fillSprite(TFT_BLACK);
  carrier_time.setTextSize(2);
  carrier_time.drawString("NOVA", 0, 0);
  carrier_time.pushSprite(3, 9, TFT_BLACK);

  //bat lvl top right
  battery.createSprite(32, 32);
  battery.setSwapBytes(true);
  battery.pushImage(0, 0, 32, 32, bat);
  battery.pushSprite(203, 1, TFT_BLACK);

  // signal top right
  signal_icon.createSprite(32, 32);
  signal_icon.setSwapBytes(true);
  signal_icon.pushImage(0, 0, 32, 32, wifi_100);
  signal_icon.pushSprite(170, 1, TFT_BLACK);


  //-------MIDDLE-TOP ROW-------




  //bellow from time the date smaller font
  date.createSprite(132, 16);
  date.setTextColor(TFT_WHITE, TFT_BLACK);
  date.fillSprite(TFT_BLACK);
  date.setTextSize(2);
  date.drawString("WE 05/07/23", 0, 0);
  date.pushSprite(53, 95, TFT_BLACK);


  unlock_txt.createSprite(144, 24);
  unlock_txt.setTextColor(TFT_WHITE, TFT_BLACK);
  unlock_txt.setTextSize(3);
  unlock_txt.drawString("^UNLOCK^", 0, 0);
  unlock_txt.pushSprite(47, 290, TFT_BLACK);

  /*

  //weather info right from time/date
  weather.createSprite(50, 50);
  weather.setSwapBytes(true);
  weather.pushImage(0, 0, 50, 50, rainy);
  weather.pushSprite(185, 60, TFT_RED);

  //bellow weather for info and temp
  weather_info.createSprite(60, 8);
  weather_info.setTextColor(TFT_WHITE, TFT_BLACK);
  weather_info.fillSprite(TFT_BLACK);
  weather_info.setTextSize(1);
  weather_info.drawString("Rainy 19*C", 0, 0);
  weather_info.pushSprite(175, 103, TFT_BLACK);

//---------BOTTOM ROW------//
*/
  //call bott left
  call_icon.createSprite(32, 32);
  call_icon.setSwapBytes(true);
  call_icon.pushImage(0, 0, 32, 32, phone);
  call_icon.pushSprite(6, 285, TFT_BLACK);
  /*
  //contacts bott left
  contacts_icon.createSprite(32, 32);
  contacts_icon.setSwapBytes(true);
  contacts_icon.pushImage(0, 0, 32, 32, contacts);
  contacts_icon.pushSprite(75, 285, TFT_BLACK);


  //messege bott cent
  messages_icon.createSprite(32, 32);
  messages_icon.setSwapBytes(true);
  messages_icon.pushImage(0, 0, 32, 32, message);
  messages_icon.pushSprite(131, 285, TFT_BLACK);

  //notes bott right
  notes_icon.createSprite(32, 32);
  notes_icon.setSwapBytes(true);
  notes_icon.pushImage(0, 0, 32, 32, notes);
  notes_icon.pushSprite(201, 285, TFT_BLACK);
*/
  //notes bott right
  flash_icon.createSprite(32, 32);
  flash_icon.setSwapBytes(true);
  flash_icon.pushImage(0, 0, 32, 32, flash_on);
  flash_icon.pushSprite(201, 285, TFT_BLACK);

  //notification bar
  /*
  notif.createSprite(220, 40);
  notif.setTextColor(TFT_WHITE, TFT_DARKGREY);
  notif.fillRoundRect(0, 0, 220, 40, 5, TFT_DARKGREY);
  notif.setTextSize(1);
  notif.drawString("Missed Call", 40, 3);
  notif.setTextSize(2);
  notif.drawString("Contact 1", 40, 16);
  notif.drawString("03:54", 155, 14);
  call_icon.pushToSprite(&notif, 3, 3, TFT_BLACK);
  notif.pushSprite(9, 115, TFT_BLACK);
  notif.pushSprite(9, 160, TFT_BLACK);
  notif.pushSprite(9, 205, TFT_BLACK);
  */
  /*

  //box sprite for all grid positions for apps / folders
  apps_grid.createSprite(220, 112);
  apps_grid.setTextColor(TFT_WHITE, TFT_BLACK);

  // all positions in x,y arrays
  int x_pos[4] = { 11, 65, 121, 175 };
  int y_pos[3] = { 3, 39, 75 };

  //loop to draw the icons
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 3; j++)
      call_icon.pushToSprite(&apps_grid, x_pos[i], y_pos[j], TFT_BLACK);
  }

  apps_grid.pushSprite(9, 155, TFT_BLACK);
  */


  //midle left kinda top big font time


  drawTime();
}





void loop() {
}
