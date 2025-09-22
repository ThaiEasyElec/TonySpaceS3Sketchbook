#include "TontSpace_4G_SER.h"


/*
	input AT\r
	reaponse : OK\r\n
*/
#define TaskDelay(x)  vTaskDelay(pdMS_TO_TICKS(x)) 
void moduleReady_()
{
	
}
void mqttReceive_(String topic,uint8_t *payload,size_t len){}
SER_4G::SER_4G()
{
	moduleReady = moduleReady_;
	mqttReceive = mqttReceive_;
}
SER_4G::~SER_4G()
{
	
}
void SER_4G::setSlot(uint8_t slot,unsigned long baud)
{
	if(slot==SLOT1 || slot==SLOT1_U || slot==SLOT2 || slot==SLOT2_U || slot==SLOT3 || slot==SLOT3_U)
	{
		Serial1.begin(baud,SERIAL_8N1,RX1,TX1);
		Serial1.setRxBufferSize(LTE_SERIAL_SIZE_RX);
		Serial1.setTimeout(SERIAL_TIME_OUT);
		initStream(&Serial1); 
	}
	else if(slot==SLOT4 || slot==SLOT4_U || slot==SLOT5 || slot==SLOT5_U || slot==SLOT6 || slot==SLOT6_U)
	{
		Serial2.begin(baud,SERIAL_8N1,RX2,TX2);
		Serial2.setRxBufferSize(LTE_SERIAL_SIZE_RX);
		Serial2.setTimeout(SERIAL_TIME_OUT);
		initStream(&Serial2);
	}
}
void SER_4G::initStream(Stream *stream)
{
	ser = stream;
}
size_t SER_4G::readLTETask()
{
	if(ser->available())
	{
		Rxbuffer = ser->readStringUntil('\n');
		if(Rxbuffer.indexOf(">")!=-1)
			greaterThanMark = true;
		Rxbuffer.trim();
		//Serial.println(Rxbuffer);
		if(!urcMessageTask())
		{
			return(Rxbuffer.length());
		}
	}
	return(0);
}
bool SER_4G::waitGreaterThanMark(unsigned long tout)
{
	greaterThanMark = false;
	unsigned long pv_t = 0;
	pv_t = millis();
	do
	{
		if(readLTETask())
		{
			pv_t = millis();
		}
		if(greaterThanMark==true)
			return true;
		TaskDelay(1); // update
	}
	while(millis()-pv_t<tout);
	return false;
}
atResp SER_4G::waitString(String data,long tout)
{
	return waitString(&data,1,tout);
}
atResp SER_4G::waitString(String data[],uint8_t len,long tout)
{
	atResp res;
	unsigned long pv_t = 0;
	pv_t = millis();
	res.temp="";
	do
	{
		if(readLTETask())
		{
			res.temp += Rxbuffer;
			for(uint8_t i=0;i<len;i++)
			{
				if(Rxbuffer.indexOf(data[i]) != -1)
				{
					res.id = i;
					res.data = Rxbuffer;
					return(res);
				}
			}
		}
		TaskDelay(1); // update
	}
	while(millis()-pv_t<tout);
	res.id = -1;
	
	return(res);
}
bool SER_4G::urcMessageTask()
{
	bool ret=false;
	if(Rxbuffer=="RDY")
	{
		(*moduleReady)();
		ret=true;
	}
	if(Rxbuffer.indexOf(F("+QMTRECV:"))!=-1)
	{
		//Serial.println(Rxbuffer);
		//+QMTRECV: 0,0,"CTRL",15,"sdfsdfsdfdsfsdf"
		int indx1 = Rxbuffer.indexOf("\"");
		int indx2 = Rxbuffer.indexOf("\"",indx1+1);
		int indx3 = Rxbuffer.indexOf(",",indx2+1);
		int indx4 = Rxbuffer.indexOf(",",indx3+1);
		int indx5 = Rxbuffer.indexOf("\"",indx4+1);
		String topic = Rxbuffer.substring(indx1+1,indx2);
		size_t len =  atol(Rxbuffer.substring(indx3+1,indx4).c_str());
		/*Serial.print("Topic: ");
		Serial.println(topic);
		Serial.print("Length: ");
		Serial.println(len);
		Serial.print("Payload: ");
		Serial.write(Rxbuffer.c_str()+indx5+1,len);
		Serial.println();
		*/
		(*mqttReceive)(topic,(uint8_t*)Rxbuffer.c_str()+indx5+1,len);
		ret=true;
	}	
	return (ret);
}
void SER_4G::printHex(uint8_t *data,size_t len)
{
	Serial.println(len);
	for(size_t i=0;i<len;i++)
	{
		Serial.print("0x");
		if(data[i]<16)
			Serial.print(0);
		Serial.print(data[i],HEX);
		Serial.print(" ");
	}
	Serial.println();
}
String SER_4G::addDoubleQuote(String str)
{
	return ("\""+str+"\"");
}



stringSplit::stringSplit(String *data,char c_split_)
{
  StrData = data;
  c_split = c_split_;
  //Serial.println(*StrData);
  numSplit = sizeMaxSplit();
}
int stringSplit::sizeMaxSplit()
{
  int len=0;
  char *dat = (char*)StrData->c_str();
    for(size_t i =0;i<StrData->length();i++)
    {
      if(dat[i]==c_split)
      {
        len++;
        //Serial.println(len);
      }
    }
    return len==0?-1:len+1;
}
String stringSplit::at(uint8_t num)
{
  String strout;
  String out="";
  if(numSplit==-1)
    return out;

  int len=0;
  char *dat = (char*)StrData->c_str();
   for(size_t i =0;i<StrData->length();i++)
    {
      if(len==num)
          out += dat[i];
      if(len>num)
      {
		strout = out.substring(0,out.length()-1); 
		strout.replace(String(c_split),"");
         return strout;
      }
      

      if(dat[i]==c_split)
      {
        len++;
        //Serial.println(len);
      } 
    }
	strout = out.substring(0,out.length()); 
	strout.replace(String(c_split),"");
    return strout; 
}

