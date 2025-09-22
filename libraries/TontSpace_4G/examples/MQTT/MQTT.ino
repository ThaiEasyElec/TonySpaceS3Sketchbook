#include "TonyS_S3.h"
#include "TontSpace_4G.h"
#include "TontSpace_4G_MQTT.h"

void moduleStartup();
void mqttReceive(String topic,uint8_t *payload,size_t len);

String    MQTT_SERV         = "";
uint16_t  MQTT_PORT         = 1883;
String    MQTT_USER         = "";
String    MQTT_PASSWORD     = "";
String    MQTT_DeviceName   = "MQTT_TONY_LTE";

void setup() {
  Serial.begin(115200);
  Tony.begin(); 
  Tony.pinMode(LED_BUILTIN, OUTPUT);
  Tony.digitalWrite(LED_BUILTIN, HIGH);
  
  LTE.setSlot(SLOT6);
  LTE.ser.moduleReady = moduleStartup;
  LTE.ser.mqttReceive = mqttReceive;
  Serial.println("Reset LTE Module");
  LTE.reset();
 
  
}

void loop() {
  if(LTE.modRDY)
  {
    if(LTE_MQTT.connected())
    {
    }
    else
    {
       if(connectMQTT())
       {
          subScribe();
       }
    }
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
  Serial.print(F("MQTT ReceiveMode Buffer: "));
  bool ret = false;
  for(uint8_t i=0;i<3;i++)
  {
    ret = LTE_MQTT.setReceiveMode(false);
    if(ret)
      break;
    delay(500);
  }
  Serial.println(ret?"OK":"Fail");
  LTE.modRDY = true;
  startupLTE();
}
bool connectMQTT()
{
  Serial.print(F("MQTT Connect to Server: "));
  if(LTE_MQTT.connectServer(MQTT_SERV,MQTT_PORT))
  {
    Serial.println("OK");
    Serial.print(F("MQTT Login: "));
    if(LTE_MQTT.login(MQTT_DeviceName,MQTT_USER,MQTT_PASS))
    {
      Serial.println("OK");  
      return true;    
    }
    else
    {
      Serial.println("Fail");
    }
  }
  else
  {
    Serial.println("Fail");
  }
  return false;
}
bool subScribe(void)
{
  String topic = "/LED";
  bool ret = LTE_MQTT.subScribe(topic);
  Serial.println("SubScribe");
  Serial.println("Topic: "+topic);
  Serial.println("Status: "+ret?"OK":"Fail");
  return ret;
}
void mqttReceive(String topic,uint8_t *payload,size_t len)
{
  Serial.println(F("<####################>"));
  Serial.print("Topic: ");
  Serial.println(topic);
  Serial.print("Length: ");
  Serial.println(len);
  Serial.print("Payload: ");
  Serial.write(payload,len);
  Serial.println();
  Serial.println(F("####################"));
  payload[len]=0;
  String strPayLoad = String((char*)payload);
  strPayLoad.toUpperCase();
  if(strPayLoad.indexOf("ON")!=-1)
   Tony.digitalWrite(LED_BUILTIN, HIGH);
  else
   Tony.digitalWrite(LED_BUILTIN, LOW);
  
}

