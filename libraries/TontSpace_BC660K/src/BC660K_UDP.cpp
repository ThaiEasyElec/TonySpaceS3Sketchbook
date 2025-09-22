#include "BC660K_UDP.h"


BC660K_UDP::BC660K_UDP()
{
	
}

void BC660K_UDP::setContextid(uint8_t id)
{
	cont_id = id;
}
void BC660K_UDP::setConnectID(uint8_t id)
{
	connect_id = id;
}
bool BC660K_UDP::open(String host,int remotePort)
{
	
	hostserver = host;
	port_ = remotePort;
	String serviceType = "UDP SERVICE";
	uint8_t access_mode = 0;
	String cmd = "AT+QIOPEN=";
	cmd += String(cont_id);
	cmd += ",";
	cmd += String(connect_id);
	cmd += ",";
	cmd += "\""+serviceType+"\"";
	cmd += ",";
	cmd += "\""+host+"\"";
	cmd += ",";
	cmd += "1";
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
	}
	return false;
}
bool BC660K_UDP::close(void)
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
bool BC660K_UDP::connected(int8_t connectID)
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
bool BC660K_UDP::send(String data)
{
	//AT+QISEND=0,5,"12345" 
	String cmd = "AT+QISEND=";
	cmd += String(connect_id);
	cmd += ",\"";
	cmd += hostserver;
	cmd += "\"";
	cmd += ",";
	cmd += String(port_);
	
	NBIOT.ser.println(cmd);
	//Serial.println(cmd);
	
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
bool BC660K_UDP::send(uint8_t *data,size_t len)
{
	//AT+QISEND=0,5,"12345" 
	String cmd = "AT+QISEND=";
	cmd += String(connect_id);
	cmd += ",\"";
	cmd += hostserver;
	cmd += "\"";
	cmd += ",";
	cmd += String(port_);
	
	NBIOT.ser.println(cmd);
	//Serial.println(cmd);
	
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

int BC660K_UDP::receive(void)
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
						size_t s = NBIOT.ser.readBytes(UDPrxBuffer,strlen.toInt());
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
uint8_t BC660K_UDP::read(void)
{
	uint8_t out;
	if(RxBufftail<RxBuffSize)
	{
		out = UDPrxBuffer[RxBufftail];
	}
	else 
	{
		return -1;
	}
	RxBufftail++;
	return out;
}
int BC660K_UDP::readBytes(uint8_t *buff,size_t len)
{
	if(len >= RxBuffSize)
	{
		len = RxBuffSize;
	}
	if(RxBufftail<RxBuffSize)
	{
		memcpy(buff,UDPrxBuffer+RxBufftail,len);
		RxBufftail += len;
		return len;
	}
	return 0;
}
