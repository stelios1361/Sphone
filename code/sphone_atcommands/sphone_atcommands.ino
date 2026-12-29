// hardware serial for gsm and gps
#include <HardwareSerial.h>

//gsm object at hardware serial port 1
HardwareSerial Gsm(1);


void setup() {
  //start serial port
  Serial.begin(115200);
  //start the gsm port
  Gsm.begin(9600, SERIAL_8N1, 32, 33);
}

void loop() {
  if (Serial.available())
    Gsm.write(Serial.read());

  if (Gsm.available())
    Serial.write(Gsm.read());
}
