#include "TonyS_S3.h"
#include "TontSpace_BC660K.h"
#include "BC660K_TCP.h"
BC660K_TCP tcp;
unsigned long pvRequest=0;
unsigned long intervalRequest=5000;
String body = "";
String header = "";
void setup() {
  Serial.begin(115200);
  Tony.begin();  //----  begin Library
  NBIOT.setSlot(SLOT1);
  startNB();
  NTPTime();
  tcp.setContextid(0);
  tcp.setConnectID(0);
  tcp.setDataFormat(DATA_FORMAT_TEXT,DATA_FORMAT_TEXT);

  body = "{\"name\": \"John Doe\", \"age\": 30, \"city\": \"New York\"}";
  header = "POST /sample-request?author=beeceptor HTTP/1.1\r\n";
  header += "Host: echo.free.beeceptor.com\r\n";
  header += "Content-Type: application/json\r\n";
  header += "Content-Length: "+String(body.length())+"\r\n";
  header += "Accept: */*\r\n";
  header += "User-Agent: QUECTEL_MODULE\r\n";
  header += "Connection: Keep-Alive\r\n";
  header += "\r\n";
       
  
}

void loop() {
  if(millis()-pvRequest>intervalRequest)
  {
    if(tcp.connected())
    {
      Serial.print("Close Socket: ");
      Serial.println(tcp.close()?"OK":"Fail");
    }
    Serial.print("Open: ");
    bool ret = tcp.open(SERVICE_TCP,"echo.free.beeceptor.com",80);
    Serial.println(ret?"OK":"Fail");
    tcp.send(header+body);     
    pvRequest = millis();
  }
  if(tcp.connected())
  {
    int len = tcp.receive();
    if(len>0)
    {
      for(size_t i=0;i<len;i++)
        Serial.write(tcp.read());
    }
  } 
}
void startNB(void)
{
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
  delay(500);
  t_cnt=0;
  Serial.println(F("Enable LED Status"));
  Serial.print(F("LED Mode: "));
  Serial.println(NBIOT.LEDMode(true)?"OK":"Fail");
  Serial.print(F("SIM Status: "));
  while(!NBIOT.getSimStatus())
  {
    delay(100);
    if((t_cnt++)>=10)
    { 
      Serial.println(F("Error!! SimCard Not Found"));
      Serial.print(F("Fail"));
      return;
    }
  }
  Serial.println(NBIOT.getSimStatus()?"OK":"Fail");
  Serial.print(F("IMSI: "));
  Serial.println(NBIOT.getIMSI());
  Serial.print(F("IMEI: "));
  String IMEI = NBIOT.getIMEI();
  Serial.println(IMEI);
  Serial.print(F("ICCID: "));
  Serial.println(NBIOT.getICCID());
  t_cnt=0;
  Serial.print(F("NetworkRegistration: "));
  while(!NBIOT.getNetworkRegis())
  {
    delay(1000);
    Serial.print(".");
    if((t_cnt++)>=30) //30 sec Timeout
    { 
      Serial.println(F("\r\nError!! Register Network TimeOUT"));
      return;
    }
  }
  Serial.println("OK");
  Serial.print(F("Operator: "));
  Serial.println(NBIOT.getOperator());
  Serial.print(F("Signal: "));
  Serial.print(String(NBIOT.getSignal())+" ");
  Serial.println(String(NBIOT.getSignalPercen())+"%");
  Serial.print(F("IPAddress: "));
  Serial.println(NBIOT.getIpAddress());
 
}
void NTPTime(void)
{
  String ntpServ[3]={"time.google.com","time1.nimt.or.th","time.navy.mi.th"};
  String str_t="";
  Serial.print(F("Get Time: "));
  for(uint8_t i=0;i<3;i++)
  {
    Serial.print(F("SET NTP: "));
    Serial.println(ntpServ[i]);
    str_t = NBIOT.setNTP(ntpServ[i]);
    if(str_t.length()>1)
      break;
  }
  if(str_t.length()<1)
  {
    Serial.println(F("SYNCNTP: Fail"));
    return;
  }
  Serial.println(str_t);
}