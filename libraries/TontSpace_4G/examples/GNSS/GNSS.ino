#include "TonyS_S3.h"
#include "TontSpace_4G.h"
#include "TontSpace_4G_GNSS.h"
void moduleStartup();
bool gnssReady = false;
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

void loop() 
{
  if(gnssReady)
  {
    Serial.print("GNSS Data: ");
    Serial.println(LTE_GNSS.getLocation());
    Serial.println("LAT: " + LTE_GNSS.Latitude);
    Serial.println("LON: " + LTE_GNSS.Longitude);
    delay(1000);
  }
  LTE.ser.readLTETask();  
}
void moduleStartup()
{
  Serial.println(F("\r\n4G LTE Module is Ready"));
  Serial.print(F("Close Echo: "));
  Serial.println(LTE.echo(false)?"OK":"Fail");
  Serial.print(F("Automatic TimeZone: "));
  Serial.println(LTE.autoTimeZone(1)?"OK":"Fail");
  delay(1000);
  Serial.print(F("TurnOn GNSS: "));
  gnssReady = LTE_GNSS.turnOn(true);
  Serial.println(gnssReady?"OK":"Fail");
}
