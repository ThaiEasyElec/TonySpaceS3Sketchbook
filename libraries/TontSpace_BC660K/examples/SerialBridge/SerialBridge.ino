#include "TonyS_S3.h"
#include "TontSpace_BC660K.h"

void setup() {
  Serial.begin(115200);
  Tony.begin();  //----  begin Library
  NBIOT.setSlot(SLOT1);
  Serial.println(F("RESET BC660K"));
  NBIOT.reset();
  uint8_t t_cnt=0;
  Serial.println(F("Wait Ready"));
  while(!NBIOT.moduleIsReady())
  {
    delay(100);
    if((t_cnt++)>=10)
    { 
      Serial.println(F("Error!! Can't Open NBIoT Module"));
      return;
    }
  }
  

}

void loop() {
 if(Serial.available())
  NBIOT.ser.write(Serial.read());
 if(NBIOT.ser.available())
  Serial.write(NBIOT.ser.read());
}