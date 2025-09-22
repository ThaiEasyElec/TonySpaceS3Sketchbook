#include "TonyS_S3.h"
#include "TontSpace_4G.h"
#include "TontSpace_4G_OTA.h"

Tony4G_OTA OTAFW;
void moduleStartup();
void setup() {
 Tony.begin(); 
  Tony.pinMode(LED_BUILTIN, OUTPUT);
  Tony.digitalWrite(LED_BUILTIN, HIGH);
  LTE.setSlot(SLOT6);
  LTE.ser.moduleReady = moduleStartup;
  Serial.println("Reset LTE Module");
  LTE.reset();
  Serial.println("Wait LTE Module Ready...");
}
void loop() {
  if(Serial.available())
  {
    //http://xxxxxx.com/xxxxxx/TonyS3LEDBlink.bin
    String OTA_URL = Serial.readStringUntil('\n');
    OTA_URL.trim();
    Serial.println(OTA_URL);
    bool ret = OTAFW.updateFirmware(OTA_URL);
    if(ret)
        ESP.restart();
     else
        Serial.println("OTA Fail...");
  }
  LTE.ser.readLTETask();
}
void startupLTE(void)
{
  uint8_t LTE_tout=0;
  Serial.println("FirstSatrt LTE");
  Serial.println("\r\nLTE Information");
  Serial.print(F("SIM Status: "));
  bool simstatus = false;
  for(uint8_t i=0;i<5;i++)
  {
    Serial.print(F("SIM Status: "));
    simstatus= LTE.getSimStatus();
    if(simstatus == 1)
      break;
    else
     delay(1000);
  }
  Serial.println(simstatus?F("OK"):F("Fail"));
  Serial.print(F("IMEI: "));
  Serial.println(LTE.getIMEI());
  Serial.print(F("IMSI: "));
  Serial.println(LTE.getIMSI());
  Serial.print(F("ICCID: "));
  Serial.println(LTE.getICCID());
  Serial.println(F("Network Register "));
  while(!LTE.getNetworkRegis())
  {
    Serial.print(".");
    delay(500);
  }
  Serial.println(F("\r\nOK"));
  Serial.print(F("Operator: "));
  Serial.println(LTE.getOperator());
  Serial.print(F("AccessTech: "));
  Serial.println(LTE.getAccessTech());
  Serial.print(F("Signal: "));
  Serial.println(LTE.getSignal());
  Serial.print(F("Network Info: "));
  Serial.println(LTE.getNetworkInfo());
  Serial.print(F("Please Enter OTA URL: "));
}
void moduleStartup()
{
  Serial.println(F("\r\n4G LTE Module is Ready"));
  Serial.print(F("Close Echo: "));
  Serial.println(LTE.echo(false)?"OK":"Fail");
  Serial.print(F("Automatic TimeZone: "));
  Serial.println(LTE.autoTimeZone(1)?"OK":"Fail");
  LTE.modRDY = true;
  startupLTE();
  
}
void otaStatus(String state)
{
  Serial.println(state);
}


