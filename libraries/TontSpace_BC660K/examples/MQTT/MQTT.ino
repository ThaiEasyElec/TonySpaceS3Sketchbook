#include "TonyS_S3.h"
#include "TontSpace_BC660K.h"
#include "BC660K_MQTT.h"

String  MQTT_server = "your MQTT Server";
long    MQTT_port   = 1883;
String  MQTT_deviceID = "BC660K";
String  MQTT_user     = "your MQTT User";
String  MQTT_password = "your MQTT Password";
String  IMEI = "NULL";
unsigned long pvPub;
unsigned long PubInterval = 1000;

void mqttReceive(String topic,uint8_t *payload,size_t len);
void setup() {
  Serial.begin(115200);
  Tony.begin();  //----  begin Library
  Tony.pinMode(LED_BUILTIN, OUTPUT);
  Tony.digitalWrite(LED_BUILTIN, LOW);
  NBIOT.setSlot(SLOT1);
  startNB();
  NTPTime();
  // MQTT Setting...
  NBIOT.ser.mqttReceive = mqttReceive;
  NBIOT_MQTT.defaultInit();
  Serial.print(F("MQTT Set KeepAlive "));
  Serial.print(String(DEFAULT_KEEPALIVE)+" Sec: "); // 120 Sec
  Serial.println(NBIOT_MQTT.keepAlive(DEFAULT_KEEPALIVE)?"OK":"Fail");
  Serial.printf("MQTT Set TimeOut %d Sec , Retry %d Times : ",DEFAULT_PKT_TIMEOUT,DEFAULT_RETRY_TIMES);//PKT_TIMEOUT 3Sec RETRY_TIMES 3 Sec 
  Serial.println(NBIOT_MQTT.setTimeOut(DEFAULT_PKT_TIMEOUT,DEFAULT_RETRY_TIMES)?"OK":"Fail");
}

void loop() {
  static uint16_t cnt=0;
  if(NBIOT_MQTT.connected())
  {
    if(millis()-pvPub>PubInterval)
    {
      String Topic = "BC660K/"+IMEI;
      String Payload = "Data Count: "+String(cnt++)+"\r\n";
             Payload +="SIgnal: "+String(NBIOT.getSignal())+" ("+String(NBIOT.getSignalPercen())+"%)\r\n";
             Payload +="Operator: "+String(NBIOT.getOperator());
      uint8_t qos = 0;
      bool res = NBIOT_MQTT.pub(Topic,Payload,qos);
      Serial.println("PUBLISH....");
      Serial.println("TOIC: "+Topic);
      Serial.println("Payload");
      Serial.println(Payload);
      Serial.print("Status: ");
      Serial.println(res?"OK":"Fail");
      Serial.println("<######################>");
      pvPub = millis();
    }
  }
  else
  {
    if(connectMQTT())
        subScribe();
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
  IMEI = NBIOT.getIMEI();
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
bool connectMQTT(void)
{
  bool ret = false;
 
  Serial.print(F("Connect to Server: "));
  if(NBIOT_MQTT.connectServer(MQTT_server,MQTT_port))
  {
    Serial.println(F("OK"));
    Serial.print(F("Login: "));
    if(NBIOT_MQTT.login( MQTT_deviceID+IMEI,MQTT_user,MQTT_password))
    {
      Serial.println(F("OK"));
      ret = true;
    }
    else
      Serial.println(F("Fail"));
  }
  else
   Serial.println(F("Fail"));
  return ret;
}
bool subScribe(void)
{
    String Topic = "BC660K/"+IMEI+"/LED";
    uint8_t qos=1;
    bool ret = NBIOT_MQTT.subScribe(Topic,qos);
    Serial.println("Subscribe: "+Topic);
    Serial.println("Status: "+ret?"OK":"Fail");
    return ret;
}
void mqttReceive(String topic,uint8_t *payload,size_t len)
{
  payload[len]=0;
  String strPayload = String((char*)payload);
  Serial.println(F("<########## MQTT Receive ##########>"));
  Serial.print("Topic: ");
  Serial.println(topic);
  Serial.print("Length: ");
  Serial.println(len);
  Serial.print("Payload: ");
  Serial.println(strPayload);
  Serial.println(F("####################"));

  strPayload.toUpperCase();
  if(strPayload.indexOf("ON")!=-1)
      Tony.digitalWrite(LED_BUILTIN, HIGH);
  else if(strPayload.indexOf("OFF")!=-1)
      Tony.digitalWrite(LED_BUILTIN, LOW);
}
