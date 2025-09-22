#include "TonyS_S3.h"
#include "TontSpace_4G.h"
#include "TontSpace_4G_HTTP.h"
Tony4G_HTTP http;
void moduleStartup();
void setup() {
  Serial.begin(115200);
  Tony.begin(); 
  Tony.pinMode(LED_BUILTIN, OUTPUT);
  Tony.digitalWrite(LED_BUILTIN, HIGH);
  
  LTE.setSlot(SLOT6);
  LTE.ser.moduleReady = moduleStartup;
  Serial.println("Reset LTE Module");
  LTE.reset();
 
  
}

void loop() {
  if(LTE.modRDY)
  {
    Serial.println("HTTP POST...");
    int ret = http.setURL("http://echo.free.beeceptor.com/sample-request?author=beeceptor",true); // true = ShowHeader
    if(ret==false)
    {
      Serial.println("Fail");
      return ;
    }
    String strPost = "{\"name\": \"John Doe\", \"age\": 30, \"city\": \"New York\"}";
    ret = http.post((uint8_t*)strPost.c_str(),strPost.length());
    if(ret==200)
    {
        Serial.print("Data Size: ");
        size_t dataSize = http.respSize();
        Serial.print(dataSize);
        Serial.println(" Bytes");
        uint8_t buff[1000];
        size_t s;
        while(s = http.read(buff,1000))
        {
            Serial.write(buff,s);
        }
    }
    delay(1000);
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