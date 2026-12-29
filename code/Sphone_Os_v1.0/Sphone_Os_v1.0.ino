//tft library
#include <TFT_eSPI.h>
//the touch controller library
#include <XPT2046_Touchscreen.h>
// hardware serial for gsm and gps
#include <HardwareSerial.h>

//the icons
#include "del.h"
#include "wifi_100.h"
#include "gsm_00.h"
#include "gsm_01.h"
#include "gsm_02.h"
#include "gsm_03.h"
#include "gsm_04.h"
#include "batt_100.h"
#include "bt_on.h"
#include "phone.h"
#include "notes.h"
#include "contacts.h"
#include "message.h"
#include "dial.h"
#include "recents.h"
#include "back_bt.h"
#include "arrow_up.h"
#include "arrow_dn.h"
#include "add_contact.h"
int z = 32; //icon width and hegiht

//define pins and variables
#define buzzer 13
#define vibratorpin 14
#define silencesw 39
#define sd_cs 12
#define   pw_key 35


//for the screen and touch
#define ROTATION 0
#define backlight 26

//the display portion for the dialer
#define DISP_X 1
#define DISP_Y 55
#define DISP_W 238
#define DISP_H 30


//for the phone dialing
#define NUM_LEN 10
String phonenum = "";
uint8_t numberIndex = 0;

//for the incoming call
String callerPhone = "";


// calibration values
float xCalM = -0.07, yCalM = -0.09; // gradients
float xCalC = 253.73, yCalC = 354.07; // y axis crossing points

//other variables
//this will tell when the pen is touched and wen not
bool pentouch = false;

//this is the state of our machine
int state = 0;
int previous_state = 0;
int came_from = 0;
//this is a flag for one time functions inside state machine
int flag = 0;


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

//other stuff
int vibrateduration = 70;
int change_state  = 0;
long lastupdate;


// Variables will change:
int ledState = HIGH;         // the current state of the output pin
int buttonState;             // the current reading from the input pin
int lastButtonState = LOW;   // the previous reading from the input pin

unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50;

//for call duration
long callStarted;
long calltime;

//touch and display objects
TFT_eSPI tft = TFT_eSPI();
XPT2046_Touchscreen ts(15);
//gsm object at hardware serial port 1
HardwareSerial Gsm(1);

//screen point class
class ScreenPoint {
  public:
    int16_t x;
    int16_t y;

    // default constructor
    ScreenPoint() {
    }

    ScreenPoint(int16_t xIn, int16_t yIn) {
      x = xIn;
      y = yIn;
    }
};
//button class to make buttons
class Button {
  public:
    int xpos;
    int ypos;
    int bwidth;
    int bheight;
    String text;

    //constructor with arguments
    Button(int bxpos, int bypos, int bwidth, int bheight, String btxt) {
      this->xpos = bxpos;
      this->ypos = bypos;
      this->bwidth = bwidth;
      this->bheight = bheight;
      this->text = btxt;
    }
    //empty constructor
    Button()
    {
    }

    bool isTouched(ScreenPoint p)
    {
      if ((p.x >= this->xpos) && (p.x <= (this->xpos + this->bwidth)) && (p.y >= this->ypos) && (p.y <= (this->ypos + this->bheight)))
        return true;
      return false;
    }
    String getName()
    {
      return this->text;
    }
};
//convert touch panel to screen coords
ScreenPoint getScreenCoords(int16_t x, int16_t y) {
  int16_t xCoord = round((x * xCalM) + xCalC);
  int16_t yCoord = round((y * yCalM) + yCalC);
  if (xCoord < 0) xCoord = 0;
  if (xCoord >= tft.width()) xCoord = tft.width() - 1;
  if (yCoord < 0) yCoord = 0;
  if (yCoord >= tft.height()) yCoord = tft.height() - 1;
  return (ScreenPoint(xCoord, yCoord));
}
//construct buttons of main screen
void constructMainScreen(Button mainScreenButtons[]) {
  mainScreenButtons[0] = Button(23, 320 - 36 + 2, z, z, "CallMain");
  mainScreenButtons[1] = Button(131, 320 - 36 + 2, z, z, "Contacts");
}
//function to draw the main screen
void drawMainScreen(Button mainScreenButtons[]) {
  //drawThe main screen
  //feel background
  tft.fillRect(0, 36, 240, 320 - 72, TFT_SKYBLUE);
  //draw bottom black bar
  tft.fillRect(0, 320 - 36, 240, 36, TFT_BLACK);
  //draw bottom icons
  tft.setSwapBytes(true);
  tft.pushImage(mainScreenButtons[0].xpos,  mainScreenButtons[0].ypos, mainScreenButtons[0].bwidth, mainScreenButtons[0].bheight, phone);
  tft.pushImage(77,  320 - 36 + 2, z, z, message);
  tft.pushImage(131, 320 - 36 + 2, z, z, contacts);
  tft.pushImage(185, 320 - 36 + 2, z, z, notes);
  tft.setSwapBytes(false);
}
//construct dialpad
void constructDialPad(Button butts[], Button extraButts[], int  numOfButtons) {
  int x = 40;
  int y = 90;
  int paddx = 55 ;
  int paddy = 40;
  int W = 50;
  int H = 30;
  for (int i = 0; i < 10; i++) {
    if (i == 0) {
      butts[0] = Button(95, y + (3 * paddy), 50, 30, String(i));
    }
    else {
      butts[i] = Button(x, y, 50, 30, String(i));
      x += paddx;
      if (i == 3) {
        y += paddy;
        x = 40;
      }
      if (i == 6) {
        y += paddy;
        x = 40;
      }
    }
  }
  y += paddy;
  x = 40;
  extraButts[0] = Button(x, y, 50, 30, "*");
  x += paddx;
  x += paddx;
  extraButts[1] = Button(x, y, 50, 30, "#");
  x -= paddx;
  y += paddy;
  extraButts[2] = Button(x, y, 50, 30, "Call");
  extraButts[3] = Button(197, 57, 40, 26, "del");
  extraButts[4] = Button(172, 320 - 36 + 2, z, z, "back");
}
//function to draw the dialpadScreen
void drawDialScreen(Button buttons[], Button extraButts[], int  numOfButtons) {
  //draw the background, number filed and all needed icons
  tft.fillRect(0, 36, 240, 320 - 72, TFT_LIGHTGREY);
  //then draw a bottom black bar
  tft.fillRect(0, 320 - 36, 240, 36, TFT_BLACK);
  // Draw number display area and frame
  tft.fillRect(DISP_X, DISP_Y, DISP_W, DISP_H, TFT_BLACK);
  tft.drawRect(DISP_X, DISP_Y, DISP_W, DISP_H, TFT_WHITE);

  //draw the delete button and other icons needed
  tft.setSwapBytes(true);
  tft.pushImage(extraButts[3].xpos,  extraButts[3].ypos, extraButts[3].bwidth, extraButts[3].bheight, del);
  tft.pushImage(extraButts[4].xpos,  extraButts[4].ypos, extraButts[4].bwidth, extraButts[4].bheight, back_bt);
  tft.setSwapBytes(false);

  //draw the rest
  tft.setTextColor(TFT_WHITE);
  //draw the 0-9 buttons
  for (int i = 0; i < numOfButtons; i++) {

    tft.fillRoundRect(buttons[i].xpos, buttons[i].ypos, buttons[i].bwidth, buttons[i].bheight, 5, TFT_BLACK);
    tft.setTextDatum(MC_DATUM);
    tft.drawString(buttons[i].text, buttons[i].xpos + (buttons[i].bwidth / 2), (buttons[i].ypos + (buttons[i].bheight / 2)) + 2, 4);
    tft.drawRoundRect(buttons[i].xpos, buttons[i].ypos, buttons[i].bwidth, buttons[i].bheight, 5, TFT_ORANGE);
  }
  //draw the * and # buttons
  for (int i = 0; i < 2; i++) {
    tft.fillRoundRect(extraButts[i].xpos, extraButts[i].ypos, extraButts[i].bwidth, extraButts[i].bheight, 5, TFT_BLACK);
    tft.setTextDatum(MC_DATUM);
    tft.drawString(extraButts[i].text, extraButts[i].xpos + (extraButts[i].bwidth / 2), (extraButts[i].ypos + (extraButts[i].bheight / 2)) + 2, 4);
    tft.drawRoundRect(extraButts[i].xpos, extraButts[i].ypos, extraButts[i].bwidth, extraButts[i].bheight, 5, TFT_ORANGE);
  }
  //draw the call button
  tft.fillRoundRect(extraButts[2].xpos, extraButts[2].ypos, extraButts[2].bwidth, extraButts[2].bheight, 5, TFT_GREEN);
  tft.setTextDatum(MC_DATUM);
  tft.drawString(extraButts[2].text, extraButts[2].xpos + (extraButts[2].bwidth / 2), (extraButts[2].ypos + (extraButts[2].bheight / 2)) + 2, 4);
  tft.drawRoundRect(extraButts[2].xpos, extraButts[2].ypos, extraButts[2].bwidth, extraButts[2].bheight, 5, TFT_ORANGE);
  //draw the call button
  tft.fillRoundRect(extraButts[2].xpos, extraButts[2].ypos, extraButts[2].bwidth, extraButts[2].bheight, 5, TFT_GREEN);
  tft.setTextDatum(MC_DATUM);
  tft.drawString(extraButts[2].text, extraButts[2].xpos + (extraButts[2].bwidth / 2), (extraButts[2].ypos + (extraButts[2].bheight / 2)) + 2, 4);
  tft.drawRoundRect(extraButts[2].xpos, extraButts[2].ypos, extraButts[2].bwidth, extraButts[2].bheight, 5, TFT_ORANGE);
}
//function to update the phonearea on the dialer screen
void updatePhoneArea(String phonenum) {
  // Update the number display field
  tft.setTextDatum(TL_DATUM);        // Use top left corner as text coord datum
  tft.setTextColor(TFT_CYAN);     // Set the font colour
  // Draw the string, the value returned is the width in pixels
  tft.drawString(phonenum, DISP_X + 4, DISP_Y + 4, 4);
  int xwidth = tft.textWidth(phonenum, 4);
  // Now cover up the rest of the line up by drawing a black rectangle.  No flicker this way
  // but it will not work with italic or oblique fonts due to character overlap.
  tft.fillRect(DISP_X + 4 + xwidth, DISP_Y + 1, DISP_W - xwidth - 41, DISP_H - 2, TFT_BLACK);
}
//function to construct outgoingcallNCscreen buttons
void constructOutgoingNC(Button butts[]) {
  butts[0] = Button((240 / 2) - 13, (320 - 35) - 13, 27, 27, "END");
}
//function to draw outgoingscreen nc
void drawOutgoingNC(Button butts[]) {
  //fill screen
  tft.fillRect(0, 36, 240, 320 - 36, TFT_NAVY);
  tft.setTextColor(TFT_WHITE);
  //draw button
  tft.fillCircle(butts[0].xpos + 13, butts[0].ypos + 13, butts[0].bwidth, TFT_RED);
  tft.setTextDatum(MC_DATUM);
  tft.drawString (butts[0].text, butts[0].xpos + 13, butts[0].ypos + 16, 4);
  //draw the outgoing text
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(TFT_YELLOW);
  tft.drawString("CALLING...", 120, (320 - 36) / 2, 4);
}
//function to construct ongoing screen buttons
void constructongoingcall(Button butts[]) {
  butts[0] = Button((240 / 2) - 13, (320 - 35) - 13, 27, 27, "END");
}
//function to draw ongoing screen
void drawongoingcall(Button butts[]) {
  //fill screen
  tft.fillRect(0, 36, 240, 320 - 36, TFT_NAVY);
  tft.setTextColor(TFT_WHITE);
  //draw button
  tft.fillCircle(butts[0].xpos + 13, butts[0].ypos + 13, butts[0].bwidth, TFT_RED);
  tft.setTextDatum(MC_DATUM);
  tft.drawString (butts[0].text, butts[0].xpos + 13, butts[0].ypos + 16, 4);
  //draw the outgoing text
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(TFT_YELLOW);
  tft.drawString("CONNECTED", 120, (320 - 36) / 2, 4);
}
//function to draw call ended screen
void drawCallEnded() {
  //fill screen
  tft.fillRect(0, 36, 240, 320 - 36, TFT_NAVY);
  //draw the outgoing text
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(TFT_YELLOW);
  tft.drawString("CALL ENDED", 120, (320 - 36) / 2, 4);
}
//function to construct incomingcall screen buttons
void constructincomingScreen(Button butts[]) {
  butts[0] = Button(30 - 13, (320 - 35) - 13, 27, 27, "ANS");
  butts[1] = Button((240 - 30) - 13, (320 - 35) - 13, 27, 27, "END");
}
//function to draw incomingcall screen
void drawincomingScreen(Button butts[], String phonenum) {
  //fill screen
  tft.fillRect(0, 36, 240, 320 - 36, TFT_NAVY);
  tft.setTextColor(TFT_WHITE);
  //draw hang button
  tft.fillCircle(butts[0].xpos + 13, butts[0].ypos + 13, butts[0].bwidth, TFT_GREEN);
  tft.setTextDatum(MC_DATUM);
  tft.drawString (butts[0].text, butts[0].xpos + 13, butts[0].ypos + 16, 4);
  //draw ans button
  tft.fillCircle(butts[1].xpos + 13, butts[1].ypos + 13, butts[1].bwidth, TFT_RED);
  tft.setTextDatum(MC_DATUM);
  tft.drawString (butts[1].text, butts[1].xpos + 13, butts[1].ypos + 16, 4);
  //draw the incoming  text
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(TFT_YELLOW);
  tft.drawString("INCOMING CALL", 120, (320 - 36) / 2, 4);
  //draw the callers number
  tft.drawString(phonenum, 120, ((320 - 36) / 2) + 26, 4);
}
//construct buttons of contacts screen
void constructContactsScreen(Button contactsScreenMain[]) {
  contactsScreenMain[0] = Button(23, 320 - 36 + 2, z, z, "Arrow_up");
  contactsScreenMain[1] = Button(77, 320 - 36 + 2, z, z, "Arrow_dn");
  contactsScreenMain[2] = Button(131, 320 - 36 + 2, z, z, "Add_cont");
  contactsScreenMain[3] = Button(185, 320 - 36 + 2, z, z, "Back");
}

//function to draw contacts screen area
void drawContactsScreen() {
  //draw the background and all needed icons
  tft.fillRect(0, 36, 240, 320 - 72, TFT_LIGHTGREY);
  //then draw a bottom black bar
  tft.fillRect(0, 320 - 36, 240, 36, TFT_BLACK);
  //add text for "contacts"
  tft.setTextColor(TFT_BLACK, TFT_LIGHTGREY);
  tft.setTextDatum(TC_DATUM);
  tft.drawString("CONTACTS", 240 / 2, 42, 4);
  //draw seperating lines
  tft.fillRect(0, 68, 240, 2, TFT_BLACK);
  tft.fillRect(0, 104, 240, 2, TFT_BLACK);
  tft.fillRect(0, 140, 240, 2, TFT_BLACK);
  tft.fillRect(0, 176, 240, 2, TFT_BLACK);
  tft.fillRect(0, 212, 240, 2, TFT_BLACK);
  tft.fillRect(0, 248, 240, 2, TFT_BLACK);
  tft.setTextColor(TFT_DARKGREY, TFT_LIGHTGREY);
  tft.setTextDatum(TL_DATUM);
  tft.drawString("Contact 1", 0, 76, 4);
  tft.drawString("Contact 2", 0, 112, 4);
  tft.drawString("Contact 3", 0, 148, 4);
  tft.setSwapBytes(true);
  tft.pushImage(166, 71, 32, 32, phone);
  tft.pushImage(203, 71, 32, 32, message);
  tft.pushImage(166, 107, 32, 32, phone);
  tft.pushImage(203, 107, 32, 32, message);
  tft.pushImage(166, 143, 32, 32, phone);
  tft.pushImage(203, 143, 32, 32, message);
  tft.pushImage(166, 179, 32, 32, phone);
  tft.pushImage(203, 179, 32, 32, message);
  tft.pushImage(166, 215, 32, 32, phone);
  tft.pushImage(203, 215, 32, 32, message);
  tft.pushImage(166, 251, 32, 32, phone);
  tft.pushImage(203, 251, 32, 32, message);
  tft.pushImage(23, 320 - 36 + 2, z, z, arrow_up);
  tft.pushImage(77, 320 - 36 + 2, z, z, arrow_dn);
  tft.pushImage(131, 320 - 36 + 2, z, z, add_contact);
  tft.pushImage(185, 320 - 36 + 2, z, z, back_bt);
  tft.setSwapBytes(false);
}

//parsing
void getIncomingCommand() {
  if (Gsm.available()) {
    incomChar = Gsm.read();
    if ((incomChar == 0x0D) | flagz) {
      flagz = true;
      if (incomChar == 0x0A) {
        switch (strcount) {
          case 0:
            FirstStr = incomStr;
            incomStr = "";
            strcount++;
            flagz = false;
            break;
          case 1:
            SecondStr = incomStr;
            incomStr = "";
            strcount++;
            flagz = false;
            break;
          case 2:
            ThirdStr = incomStr;
            incomStr = "";
            strcount++;
            flagz = false;
            break;
          case 3:
            FourthStr = incomStr;
            incomStr = "";
            strcount++;
            flagz = false;
            break;
          case 4:
            FifthStr = incomStr;
            incomStr = "";
            strcount++;
            flagz = false;
            break;
          case 5:
            SixthStr = incomStr;
            incomStr = "";
            strcount++;
            flagz = false;
            break;
          default:
            strcount++;
            flagz = false;
            incomStr = "";
        }
      }
    } else {
      incomStr += incomChar;
    }
  }
}




void clearIncomingCommand() {
  FirstStr = "";
  SecondStr = "";
  ThirdStr = "";
  FourthStr = "";
  FifthStr = "";
  SixthStr = "";
  strcount = 0;
}

void vibrate() {
  digitalWrite(vibratorpin, HIGH);
  delay(vibrateduration);
  digitalWrite(vibratorpin, LOW);
}

int getSignalLvl() {
  char tempchar;
  String tempstr;
  Gsm.print("AT+CSQ");
  Gsm.write(0x0D);
  Gsm.write(0x0A);
  delay(180);
  while (Gsm.available()) {
    tempchar = Gsm.read();
    if (tempchar == 'O' | flagz) {
      flagz = true;
      if (tempchar == 'K')
      {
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
  return tempstr.substring(16, tempstr.indexOf(",")).toInt();
}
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
      if (tempchar == 'K')
      {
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

void updateSignal(int Signallvl) {
  tft.setSwapBytes(true);
  if (Signallvl < 10) {
    tft.pushImage(240 - 69, 2, z, z, gsm_00);
  } else if (Signallvl > 10 & Signallvl < 12) {
    tft.pushImage(240 - 69, 2, z, z, gsm_01);
  } else if (Signallvl > 12 & Signallvl < 14) {
    tft.pushImage(240 - 69, 2, z, z, gsm_02);
  } else if (Signallvl > 15 & Signallvl < 16) {
    tft.pushImage(240 - 69, 2, z, z, gsm_03);
  } else if (Signallvl > 16) {
    tft.pushImage(240 - 69, 2, z, z, gsm_04);
  }
  tft.setSwapBytes(false);

}
void updateTime(String timenow) {
  int padding = tft.textWidth("99:99", 4);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextPadding(padding);
  tft.setTextDatum(TL_DATUM);
  tft.drawString(timenow, 0, 6, 4);
  //tft.setTextPadding(0);
}


//main screen buttons
Button buttoncallmain, buttoncontacts;
Button mainScreenButtons[] = {buttoncallmain, buttoncontacts};

//dialler screen buttons
Button dialpadButtons[10] = {};
Button buttonstar, buttonhash, buttondel, buttonCall, buttonback;
Button dialerscreenButtons[] = {buttonstar, buttonhash, buttonCall, buttondel, buttonback};

//out going call buttons(not conected)
Button outgoingnotconectedhang;
Button outgoingNCscreenButtons[] = {outgoingnotconectedhang};

//incoming call buttons
Button incomingHang, incomingAns;
Button incomingScreenbuttons[] = {incomingHang, incomingAns};

//ongoing call buttons
Button ongoingcallhang;
Button ongoingcallscreenButtons[] = {ongoingcallhang};

//contacts screen buttons
Button contacts_back, contacts_up, contacts_dn, contacts_add;
Button contactsMainButtons[] = {contacts_back, contacts_up, contacts_dn, contacts_add};

String names[]     = {"Contact 1", "Contact 2", "Contact 3", "Contact 4"};
String phoneNums[] = {"+301234567891", "+301234567892", "+301234567893", "+301234567894"};

void setup() {
  //start serial port
  Serial.begin(115200);
  //make the backlight allways on
  pinMode(backlight, OUTPUT);
  digitalWrite(backlight, HIGH);
  //the vibrator output
  pinMode(vibratorpin, OUTPUT);
  //the pw_key
  pinMode(pw_key, INPUT);
  //the sd_cs
  pinMode(sd_cs, OUTPUT);
  digitalWrite(sd_cs, HIGH);
  //start tft lcd and touch and set rotation
  tft.begin();
  tft.setRotation(ROTATION);
  ts.begin();
  ts.setRotation(ROTATION);
  //start the gsm port
  Gsm.begin(9600, SERIAL_8N1, 32, 33);
  //temp for now
  tft.fillRect(0, 0, 240, 36, TFT_BLACK);
  tft.setSwapBytes(true);
  tft.pushImage(240 - 32, 2, z, z, batt_100);
  tft.pushImage(240 - 101, 2, z, z, wifi_100);
  tft.pushImage(240 - 69, 2, z, z, gsm_00);
  tft.pushImage(240 - 138, 2, z, z, bt_on);
  tft.setSwapBytes(false);
  strcount = 0;
  updateTime(getTime());
  delay(200);
  updateSignal(getSignalLvl());
}

void loop() {

  int reading = digitalRead(pw_key);
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }
  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;
      if (buttonState == HIGH) {
        ledState = !ledState;
      }
    }
  }
  digitalWrite(backlight, ledState);
  lastButtonState = reading;

  //stuff inside here will only be called / run only every X amount of time
  // X = SECONDS/1000;
  if ((millis() - lastupdate) >= 5000) {
    updateTime(getTime());
    updateSignal(getSignalLvl());
    lastupdate = millis();
  }


  ScreenPoint sp;
  getIncomingCommand();
  if (SecondStr == "RING" & FourthStr.substring(0, 5) == "+CLIP") {
    Serial.print("SomeOne is calling!! Number: ");
    Serial.println(FourthStr.substring(8, 21));
    for (int i = 0; i < 4; i++) {
      Serial.println(phoneNums[i]);
      Serial.println(FourthStr.substring(8, 21));
      Serial.println(phoneNums[i] == FourthStr.substring(8, 21));
      if (phoneNums[i] == FourthStr.substring(8, 21)) {
        callerPhone = names[i];
      }
    }
    if (callerPhone == "") {
      callerPhone = FourthStr.substring(8, 21);
    }
    clearIncomingCommand();
    //important change state only once!
    if (!change_state) {
      came_from = state ;
      change_state = 1;
    }
    Serial.print("coming from: ");
    Serial.println(came_from);
    state = 4;
    flag = 0;
  }
  else if (SecondStr == "NO CARRIER") {
    Serial.println("CALL ENDED");
    clearIncomingCommand();
    if (state == 3) {
      state = 5;
      flag = 0;
    } else if (state == 4) {
      state = came_from;
      flag = 0;
    }
    change_state = 0;
  }
  else if (SecondStr == "MO RING") {
    Serial.println("CALLING...");
    clearIncomingCommand();

  }
  else if (SecondStr == "MO CONNECTED") {
    Serial.println("CALL CONNECTED");
    clearIncomingCommand();
    if (state == 2) {
      state = 3;
      flag = 0;
    }
  } else if (FourthStr == "OK" | ThirdStr == "OK") {
    Serial.println("Recieved ok clearing buffers");
    clearIncomingCommand();

  }
  switch (state) {
    //case 0 we are in the main screen waiting for any input
    case 0:
      //draw the main screen and the buttons
      //this will run only once cause of flag
      if (!flag) {
        //draw and construct main screen
        constructMainScreen(mainScreenButtons);
        drawMainScreen(mainScreenButtons);
        Serial.print("State: ");
        Serial.println(state);
        Serial.print("Previous state: ");
        Serial.println(previous_state);
        flag = 1;
      }
      //if we got a touch
      if (ts.touched() && (!pentouch) && ledState) {
        TS_Point p = ts.getPoint();
        sp = getScreenCoords(p.x, p.y);
        //check were the touch was
        for (int i = 0; i < 2; i++) {
          if (mainScreenButtons[i].isTouched(sp)) {
            if (mainScreenButtons[i].getName() == "CallMain") {
              Serial.println("call touched");
              //vibrate to give a feedback
              vibrate();
              //set pentouch to true
              pentouch = true;
              //set flag to 0 for the next state
              flag = 0;
              //save the current state as previous state
              previous_state = state;
              //set the state to the one we want to jump to
              state = 1;
            }
            else if (mainScreenButtons[i].getName() == "Contacts") {
              Serial.println("Contacts touched ");
              //vibrate to give a feedback
              vibrate();
              //set pentouch to true
              pentouch = true;
              //set flag to 0 for the next state
              flag = 0;
              //save the current state as previous state
              previous_state = state;
              //set the state to the one we want to jump to
              state = 6;
            }
          }
        }
        // until the user has lifted the pen from the device
        //the pentuch will remain true thus preventing it from phantom presses when changing screens
      } else if (!ts.touched()) {
        pentouch = false;
      }
      break;
    case 1:
      //case 1 we are in the dialer screen
      if (!flag) {
        //draw the dialer screen and buttons
        constructDialPad(dialpadButtons, dialerscreenButtons, 10);
        drawDialScreen(dialpadButtons, dialerscreenButtons, 10);
        Serial.print("State: ");
        Serial.println(state);
        Serial.print("Previous state: ");
        Serial.println(previous_state);
        flag = 1;
      }
      //if we got a touch
      if (ts.touched() && (!pentouch) && ledState) {
        TS_Point p = ts.getPoint();
        sp = getScreenCoords(p.x, p.y);
        //check were the touch was
        //dialer buttons loop 0-9
        for (int i = 0; i < 10; i++) {
          //check if any of them was pressed
          if (dialpadButtons[i].isTouched(sp))
          {
            //vibrate to give a feedback
            vibrate();
            //if the number of digits added to the phone number is less than 10
            if (numberIndex < NUM_LEN) {
              //get the name of the button (will return 0-9 as a string)
              //and add it to the phonenum string
              phonenum.concat( dialpadButtons[i].getName());
              //increase the index
              numberIndex++;
              //debuging print the number !
              Serial.print("Phone number: ");
              Serial.println(phonenum);
            }
            //set pentouch to true
            pentouch = true;
          }
        }
        //for loop for the rest of the buttons
        for (int i = 0; i < 5; i++) {
          //then test each condition to see what button was pressed and take actions from there
          if (dialerscreenButtons[i].isTouched(sp)) {
            //if * or # was pressed
            if (dialerscreenButtons[i].getName() == "*" | dialerscreenButtons[i].getName() == "#" ) {
              //vibrate to give a feedback
              vibrate();
              //if the number of digits added to the phone number is less than 10
              if (numberIndex < NUM_LEN) {
                //get the name of the button
                //and add it to the phonenum string
                phonenum.concat(dialerscreenButtons[i].getName());
                //increase the index
                numberIndex++;
                //debuging print the number !
                Serial.print("Phone number: ");
                Serial.println(phonenum);
              }
              //set pentouch to true
              pentouch = true;
              //if the delete button was pressed delete a digit from the number
            } else if (dialerscreenButtons[i].getName() == "del") {
              //vibrate to give a feedback
              vibrate();
              //only if the index is bigger than 0 (thus the string has something left to it)
              if (numberIndex > 0) {
                //decrease the index
                numberIndex--;
                //return the substring from 0 to numberIndex
                //example  69XXXX
                //         012345
                //numberIndex will be 5
                //if numberIndex-- then numberIndex = 4
                //then the substring of the above will be (0,4)
                //         69XXX
                //         01234
                phonenum = phonenum.substring(0, numberIndex);
              }
              //set pentouch to true
              pentouch = true;
              //user pressed the call button
            } else if (dialerscreenButtons[i].getName() == "Call") {
              //vibrate to give a feedback
              vibrate();
              //send a call command to the at module
              Gsm.print("ATD");
              Gsm.print(phonenum);
              Gsm.print(";");
              Gsm.write(0x0D);
              Gsm.write(0x0A);
              //reset index and phone num string
              phonenum = "";
              numberIndex = 0;
              //set pentouch to true
              pentouch = true;
              //set flag to 0 for the next state
              flag = 0;
              //save the current state as previous state
              previous_state = state;
              //set the state to the one we want to jump to
              state = 2;
              //user pressed the back button
            } else if (dialerscreenButtons[i].getName() == "back") {
              //vibrate to give a feedback
              vibrate();
              //reset index and phone num string
              phonenum = "";
              numberIndex = 0;
              //set pentouch to true
              pentouch = true;
              //set flag to 0 for the next state
              flag = 0;
              //set the state to the one we want to jump to
              state = 0;
            }
          }
        }
        // until the user has lifted the pen from the device
        //the pentuch will remain true thus preventing it from phantom presses when changing screens
      } else if (!ts.touched()) {
        pentouch = false;
      }
      //finally after all that update the phone area
      updatePhoneArea(phonenum);
      break;
    case 2:
      //case 2 we are in the outgoing call screen
      if (!flag) {
        //draw tha outgoing screen and the buttons
        constructOutgoingNC(outgoingNCscreenButtons);
        drawOutgoingNC(outgoingNCscreenButtons);
        Serial.print("State: ");
        Serial.println(state);
        Serial.print("Previous state: ");
        Serial.println(previous_state);
        flag = 1;
      }
      //if we got a touch
      if (ts.touched() && (!pentouch) && ledState) {
        TS_Point p = ts.getPoint();
        sp = getScreenCoords(p.x, p.y);
        //check were the touch was
        //hang pressed
        if (outgoingNCscreenButtons[0].isTouched(sp)) {
          //vibrate to give a feedback
          vibrate();
          //send the hang command to the gsm module
          Gsm.write("ATH");
          Gsm.write(0x0D);
          Gsm.write(0x0A);
          //set pentouch to true
          pentouch = true;
          //set flag to 0 for the next state
          flag = 0;
          //set the state to the one we want to jump to
          state = previous_state;
          //where we came from initialy is s.1
          came_from = 1;
        }
        // until the user has lifted the pen from the device
        //the pentuch will remain true thus preventing it from phantom presses when changing screens
      } else if (!ts.touched()) {
        pentouch = false;
      }
      break;

    case 3:
      //case 3 user pressed call so we are on the outgoing call screen
      if (!flag) {
        constructongoingcall(ongoingcallscreenButtons);
        drawongoingcall(ongoingcallscreenButtons);
        Serial.print("State: ");
        Serial.println(state);
        Serial.print("Previous state: ");
        Serial.println(previous_state);
        flag = 1;
      }
      //if we got a touch
      if (ts.touched() && (!pentouch) && ledState) {
        TS_Point p = ts.getPoint();
        sp = getScreenCoords(p.x, p.y);
        //check were the touch was
        //hang pressed
        if (ongoingcallscreenButtons[0].isTouched(sp)) {
          //vibrate to give a feedback
          vibrate();
          //send the hang command to the gsm module
          Gsm.write("ATH");
          Gsm.write(0x0D);
          Gsm.write(0x0A);
          //set pentouch to true
          pentouch = true;
          //set flag to 0 for the next state
          flag = 0;
          //set the state to the one we want to jump to
          state = 5;
        }
        // until the user has lifted the pen from the device
        //the pentuch will remain true thus preventing it from phantom presses when changing screens
      } else if (!ts.touched()) {
        pentouch = false;
      }
      break;
    case 4:
      //case 4 is the incoming call screen
      if (!flag) {
        constructincomingScreen(incomingScreenbuttons);
        drawincomingScreen(incomingScreenbuttons, callerPhone);
        Serial.print("State: ");
        Serial.println(state);
        Serial.print("Previous state: ");
        Serial.println(previous_state);
        flag = 1;
      }
      //if we got a touch
      if (ts.touched() && (!pentouch) && ledState) {
        TS_Point p = ts.getPoint();
        sp = getScreenCoords(p.x, p.y);
        //test with a for loop the 2 buttons
        for (int i = 0; i < 2; i++) {
          //if one of the buttons was pressed
          if (incomingScreenbuttons[i].isTouched(sp)) {
            //if the ans button was pressed the user picked up the call
            if (incomingScreenbuttons[i].getName() == "ANS") {
              //vibrate to give a feedback
              vibrate();
              //send the gsm command to pick up the call
              Gsm.write("ATA");
              Gsm.write(0x0D);
              Gsm.write(0x0A);
              //set flag to 0 for the next state
              flag = 0;
              //set the state to the one we want to jump to
              state = 3;
              //set pentouch to true
              pentouch = true;
            } else if (incomingScreenbuttons[i].getName() == "END") {
              //vibrate to give a feedback
              vibrate();
              //send the gsm command to pick up the call
              Gsm.write("ATH");
              Gsm.write(0x0D);
              Gsm.write(0x0A);
              //set flag to 0 for the next state
              flag = 0;
              //set the state to the one we want to jump to
              state = came_from;
              //set pentouch to true
              pentouch = true;
            }
          }
        }
      } else if (!ts.touched()) {
        pentouch = false;
      }
      break;
    //call ended
    case 5:
      if (!flag) {
        drawCallEnded();
        Serial.print("State: ");
        Serial.println(state);
        Serial.print("Previous state: ");
        Serial.println(previous_state);
        flag = 1;
      }
      //delay a bit
      delay(750);
      //set flag to 0 for the next state
      flag = 0;
      //set the state to the one we want to jump to
      state = came_from;
      break;
    //user pressed contacts
    case 6:
      if (!flag) {
        constructContactsScreen(contactsMainButtons);
        drawContactsScreen();
        flag = 1;
      }
      if (ts.touched() && (!pentouch) && ledState) {
        TS_Point p = ts.getPoint();
        sp = getScreenCoords(p.x, p.y);
        //check were the touch was
        //check if we got a touch
        for (int i = 0; i < 4; i++) {
          if (contactsMainButtons[i].isTouched(sp)) {
            if (contactsMainButtons[i].getName() == "Arrow_up") {
              Serial.println("Arrow_up");
              //vibrate to give a feedback
              vibrate();
              //set pentouch to true
              pentouch = true;
            }
            else if (contactsMainButtons[i].getName() == "Arrow_dn") {
              Serial.println("Arrow_dn");
              //vibrate to give a feedback
              vibrate();
              //set pentouch to true
              pentouch = true;
            }
            else if (contactsMainButtons[i].getName() == "Add_cont") {
              Serial.println("Add_cont");
              //vibrate to give a feedback
              vibrate();
              //set pentouch to true
              pentouch = true;
            }
            else if (contactsMainButtons[i].getName() == "Back") {
              Serial.println("Back");
              //vibrate to give a feedback
              vibrate();
              //set pentouch to true
              pentouch = true;
              //set flag to 0 for the next state
              flag = 0;
              //set the state to the one we want to jump to
              state = 0;
            }
          }
        }
      }
      // until the user has lifted the pen from the device
      //the pentuch will remain true thus preventing it from phantom presses when changing screens
      else if (!ts.touched()) {
        pentouch = false;
      }
      break;

    default :
      break;

  }

  if (Serial.available()) {
    Gsm.write(Serial.read());
  }

}
