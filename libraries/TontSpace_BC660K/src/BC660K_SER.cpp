#include "BC660K_SER.h"

void moduleReady_(){}
void mqttReceive_(String topic,uint8_t *payload,size_t len){}

SER_BC660K::SER_BC660K()
{
	moduleReady = moduleReady_;
	mqttReceive = mqttReceive_;
}
SER_BC660K::~SER_BC660K()
{
	serch = 1;
}
void SER_BC660K::init(int tx,int rx,unsigned long baud ,uint8_t ch)
{
	if(ch==1)
	{
		Serial1.setRxBufferSize(BC660K_SERIAL_SIZE_RX);
		Serial1.begin(baud,SERIAL_8N1,rx,tx);
		Serial1.setTimeout(SERIAL_TIME_OUT);
		initStream(&Serial1); 
		serch = 1;
		Serial.println("initial Serial: 1");
	}
	if(ch==2)
	{
		Serial2.setRxBufferSize(BC660K_SERIAL_SIZE_RX);
		Serial2.begin(baud,SERIAL_8N1,rx,tx);
		Serial2.setTimeout(SERIAL_TIME_OUT);
		initStream(&Serial2); 
		serch = 2;
		Serial.println("initial Serial: 2");
	}
}
void SER_BC660K::initStream(Stream *stream)
{
	ser = stream;
}
size_t SER_BC660K::readLTETask()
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
bool SER_BC660K::urcMessageTask()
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
		//+QMTRECV: 2,0,"SPOS0014204844/CMD","1234"
		//+QMTRECV: 0,0,"CTRL","1234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890"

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
	else if(Rxbuffer.indexOf(F("+QIURC: \"recv\""))!=-1)
	{
		/*Serial.print(Rxbuffer);
		int index1 = Rxbuffer.indexOf(",");
		int index2 = Rxbuffer.indexOf(",",index1+1);
		int index3 = Rxbuffer.indexOf(",",index2+1);
		int connectID = Rxbuffer.substring(index1+1,index2).toInt();
		int dataLength = Rxbuffer.substring(index2+1,index3).toInt();
		Serial.println("\r\nconnectID: "+String(connectID));
		Serial.println("DataLength: "+String(dataLength));
		*/
	}
	/*if(Rxbuffer.indexOf(F("+CSQ:"))!=-1)
	{
		 signal = 0;
		int indx1 = Rxbuffer.indexOf(" ");
		int indx2 = Rxbuffer.indexOf(",");
		if((indx1!=-1)&&(indx2!=-1))
		{
			signal = Rxbuffer.substring(indx1+1,indx2).toInt();
			waitString("OK");
		}
	}
	*/
	return (ret);
}

atResp SER_BC660K::waitString(String data,long tout)
{
	return waitString(&data,1,tout);
}
atResp SER_BC660K::waitString(String data[],uint8_t len,long tout)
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
				vTaskDelay(pdMS_TO_TICKS(1)); 
			}
		}
		vTaskDelay(pdMS_TO_TICKS(1));
	}
	while(millis()-pv_t<tout);
	res.id = -1;
	
	return(res);
}
bool SER_BC660K::waitGreaterThanMark(unsigned long tout)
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
	}
	while(millis()-pv_t<tout);
	return false;
}

void SER_BC660K::printHex(uint8_t *data,size_t len)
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
String SER_BC660K::addDoubleQuote(String str)
{
	return ("\""+str+"\"");
}


//////////////////////////////////////////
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
