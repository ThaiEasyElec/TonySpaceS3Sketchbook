#include "TonyS_S3.h"
#include "TontSpace_4G.h"

void setup() {
  Tony.begin(); 
  Tony.pinMode(LED_BUILTIN, OUTPUT);
  Tony.digitalWrite(LED_BUILTIN, HIGH);
  LTE.setSlot(SLOT6);
  Serial.println("Reset LTE Module");
  LTE.reset();
  Serial.println("Wait LTE Module Ready...");
}
void loop() {
  if(Serial.available())
  {
    LTE.ser.write(Serial.read());
  }
  if(LTE.ser.available())
  {
    Serial.write(LTE.ser.read());
  }
}


