#include "TonyS_S3.h"
#include "TontSpace_BC660K.h"
#include "BC660K_UDP.h"
BC660K_UDP udp;
unsigned long pvRequest=0;
unsigned long intervalRequest=1000;
void setup() {
  Serial.begin(115200);
  Tony.begin();  //----  begin Library
  NBIOT.setSlot(SLOT1);
  startNB();
  NTPTime();
  udp.setContextid(0);
  udp.setConnectID(0);
  Serial.print("Open: ");
  bool ret = udp.open("157.230.253.156",41234);
  Serial.println(ret?"OK":"Fail");
  Serial.print("Connected: ");
  ret = udp.connected();
  Serial.println(ret?"OK":"Fail");
   Serial.print("Send: ");
    ret = udp.send("Hello UDP...");
   Serial.println(ret?"OK":"Fail");
   delay(500);

}

void loop() {
  
  if(millis()-pvRequest>intervalRequest)
  {
    bool ret;
    static uint8_t cnt=0;
    if(!udp.connected())
    {
      Serial.print("Open: ");
      ret = udp.open("157.230.253.156",41234);
      Serial.println(ret?"OK":"Fail");
    }
   
    Serial.print("Send: ");
    ret = udp.send("Hello UDP..."+String(cnt++));
    Serial.println(ret?"OK":"Fail");  
    pvRequest = millis();
  }
  if(udp.connected())
  {
    int len = udp.receive();
    if(len>0)
    {
      Serial.println("<<UDP Receive>>");
      for(size_t i=0;i<len;i++)
      {
        Serial.write(udp.read());
      }
      Serial.println("\r\n<<   END   >>");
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