#include "BC660K_TCP.h"

BC660K_TCP::BC660K_TCP()
{
	
}
void BC660K_TCP::setContextid(uint8_t id)
{
	cont_id = id;
}
void BC660K_TCP::setConnectID(uint8_t id)
{
	connect_id = id;
}
bool BC660K_TCP::setDataFormat(uint8_t send,uint8_t receive)
{
	String cmd = "AT+QICFG=\"dataformat\",";
	cmd = String(send);
	cmd = ",";
	cmd = String(receive);
	NBIOT.ser.println(cmd);
	atResp res = NBIOT.ser.waitString(F("OK"),3000);
	if(res.id==0)
	{
		return true;
	}
	return false;
}
bool BC660K_TCP::setViewMode(uint8_t mode)
{
	String cmd = "AT+QICFG=\"viewmode\",";
	cmd = String(mode);
	NBIOT.ser.println(cmd);
	atResp res = NBIOT.ser.waitString(F("OK"),3000);
	if(res.id==0)
	{
		return true;
	}
	return false;
	
}
bool BC660K_TCP::setShowLength(uint8_t mode)
{
	String cmd = "AT+QICFG=\"showlength\",";
	cmd = String(mode);
	NBIOT.ser.println(cmd);
	atResp res = NBIOT.ser.waitString(F("OK"),3000);
	if(res.id==0)
	{
		return true;
	}
	return false;
}

bool BC660K_TCP::open(String serviceType,String host,int port,int remotePort,uint8_t access_mode)
{
	
	String cmd = "AT+QIOPEN=";
	cmd += String(cont_id);
	cmd += ",";
	cmd += String(connect_id);
	cmd += ",";
	cmd += "\""+serviceType+"\"";
	cmd += ",";
	cmd += "\""+host+"\"";
	cmd += ",";
	cmd += String(port);
	cmd += ",";
	cmd += String(remotePort);
	cmd += ",";
	cmd += String(access_mode);
	
	NBIOT.ser.println(cmd);
	//Serial.println(cmd);
	atResp res = NBIOT.ser.waitString(F("OK"),3000);
	if(res.id==0)
	{
		res = NBIOT.ser.waitString("+QIOPEN: "+String(cont_id)+","+ String(connect_id),3000);
		if(res.id==0)
			return true;
		else
			Serial.println(res.data);
	}
	else
			Serial.println(res.data);
	return false;
}
bool BC660K_TCP::close(void)
{
	String cmd = "AT+QICLOSE=";
	cmd += String(cont_id);
	NBIOT.ser.println(cmd);
	//Serial.println(cmd);
	atResp res = NBIOT.ser.waitString(F("OK"),3000);
	if(res.id==0)
	{
		return true;
	}
	return false;
}
bool BC660K_TCP::connected(int8_t connectID)
{
	uint8_t id;
	String cmd = "AT+QISTATE=";
	cmd += "1,"; // use connectID
	if(connectID == -1)
		id = connect_id;
	else
		id = connectID;
	
	cmd += String(id);
	NBIOT.ser.println(cmd);
	//Serial.println(cmd);
	String strresp[2] = {"+QISTATE:","OK"}; 
	atResp res = NBIOT.ser.waitString(strresp,2,3000);
	if(res.id==0)
	{
		if(res.data.indexOf("+QISTATE: "+String(id))!=-1)
		{
			res = NBIOT.ser.waitString(F("OK"),3000);
			if(res.id==0)		
				return true;
		}
		else
			return false;	
		
	}
	else if(res.id==1)
		return false;
	return false;
}
bool BC660K_TCP::send(String data)
{
	//AT+QISEND=0,5,"12345" 
	String cmd = "AT+QISEND=";
	cmd += String(connect_id);
	/*cmd += ",";
	cmd += String(data.length());
	cmd += ",";
	cmd += data;
	*/
	NBIOT.ser.println(cmd);
	bool ret = false;
	unsigned long pv_t = millis();
	do
	{
		 if(NBIOT.ser.available())
		 {
			char c =  NBIOT.ser.read();
			if(c == '>')
				ret = true;
		 }
	}
	while(millis()-pv_t<1000);
	if(ret == false)
		return ret;

	NBIOT.ser.print(data);
	NBIOT.ser.write(0x1A);
	//Serial.println(cmd);
	atResp res = NBIOT.ser.waitString(F("OK"),3000);
	if(res.id==0)
	{
		res = NBIOT.ser.waitString(F("SEND OK"),3000);
		if(res.id==0)
			return true;
	}
	else
		Serial.println(res.data);

	return false;
}
bool BC660K_TCP::send(uint8_t *data,size_t len)
{
	//AT+QISEND=0,5,"12345" 
	String cmd = "AT+QISEND=";
	cmd += String(connect_id);
	/*cmd += ",";
	cmd += String(data.length());
	cmd += ",";
	cmd += data;
	*/
	NBIOT.ser.println(cmd);
	bool ret = false;
	unsigned long pv_t = millis();
	do
	{
		 if(NBIOT.ser.available())
		 {
			char c =  NBIOT.ser.read();
			if(c == '>')
				ret = true;
		 }
	}
	while(millis()-pv_t<1000);
	if(ret == false)
		return ret;

	NBIOT.ser.write(data,len);
	NBIOT.ser.write(0x1A);
	//Serial.println(cmd);
	atResp res = NBIOT.ser.waitString(F("OK"),3000);
	if(res.id==0)
	{
		res = NBIOT.ser.waitString(F("SEND OK"),3000);
		if(res.id==0)
			return true;
	}
	else
		Serial.println(res.data);

	return false;
}
int BC660K_TCP::receive(void)
{
	//AT+QIRD=0,512
	String cmd = "AT+QIRD=";
	cmd += String(connect_id);
	cmd += ",";
	cmd += String(RX_BUFF_SIZE);
	NBIOT.ser.println(cmd);
	unsigned long pvT = millis();
	do
	{
		if(NBIOT.ser.available())
		{
			char c = NBIOT.ser.read();
			if(c=='+')
			{
				String cmd = NBIOT.ser.readStringUntil(' ');
				if(cmd == "QIRD:")
				{
					c = NBIOT.ser.read();
					if(c =='0')
					{
						NBIOT.ser.readStringUntil('\n');
						NBIOT.ser.waitString(F("OK"));
						RxBufftail=-1;
						return -1;
					}
					else
					{
						String strlen="";
						strlen += c;
						strlen +=NBIOT.ser.readStringUntil(',');
						//Serial.println("len: "+strlen);
						NBIOT.ser.readStringUntil('\"');
						size_t s = NBIOT.ser.readBytes(TCPrxBuffer,strlen.toInt());
						NBIOT.ser.readStringUntil('\n');
						NBIOT.ser.waitString(F("OK"));
						RxBuffSize = s;
						RxBufftail=0;
						return(s);
					}
						
				}
			}
		}
		
	}
	while(millis()-pvT<1000);
	RxBufftail=-1;
   return -1;
}
uint8_t BC660K_TCP::read(void)
{
	uint8_t out;
	if(RxBufftail<RxBuffSize)
	{
		out = TCPrxBuffer[RxBufftail];
	}
	else 
	{
		return -1;
	}
	RxBufftail++;
	return out;
}
int BC660K_TCP::readBytes(uint8_t *buff,size_t len)
{
	if(len >= RxBuffSize)
	{
		len = RxBuffSize;
	}
	if(RxBufftail<RxBuffSize)
	{
		memcpy(buff,TCPrxBuffer+RxBufftail,len);
		RxBufftail += len;
		return len;
	}
	return 0;
}