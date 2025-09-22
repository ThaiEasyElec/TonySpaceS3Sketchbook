#include "TontSpace_4G_MQTT.h"

Tony4G_MQTT LTE_MQTT;

static uint16_t msgID=0;

Tony4G_MQTT::Tony4G_MQTT()
{
	_client_id = DEFAULT_CLIENT_ID;
}
Tony4G_MQTT::~Tony4G_MQTT()
{
	
}
void Tony4G_MQTT::setClientID(uint8_t id)
{
	if((id >=0)&&(id <=5))
		_client_id = id;
}
bool Tony4G_MQTT::setReceiveMode(bool mode)
{
	String cmd = "AT+QMTCFG=\"recv/mode\",";
	cmd += String(_client_id);
	cmd +=",";
	cmd += String(mode);
	cmd +=",";
	cmd += "1";
	LTE.ser.println(cmd);
	atResp res = LTE.ser.waitString(F("OK"));
	if(res.id==0)
	{
		return true;
	}
	return false;
}
bool Tony4G_MQTT::connectServer(String addr,uint16_t port)
{
	String cmd = "AT+QMTOPEN=";
	cmd += String(_client_id);
	cmd +=",";
	cmd += LTE.ser.addDoubleQuote(addr);
	cmd +=",";
	cmd += String(port);
	LTE.ser.println(cmd);
	atResp res = LTE.ser.waitString(F("OK"));
	if(res.id==0)
	{
		Serial.println("PASS OK");
		cmd = "+QMTOPEN: "+String(_client_id)+",0";
		res = LTE.ser.waitString(cmd,5000);
		if(res.id==0)
			return true;
		else
		{
			cmd = "+QMTOPEN: "+String(_client_id)+",2";
			if(res.temp.indexOf(cmd)!=-1)
			{
				Serial.println("Close..");
				close();
			}
		}
	}
	Serial.println(res.temp);
	return false;
	
}
bool Tony4G_MQTT::login(String clientID,String user,String passwd)
{
	String cmd = "AT+QMTCONN=";
	cmd += String(_client_id);
	cmd +=",";
	cmd += LTE.ser.addDoubleQuote(clientID);
	cmd +=",";
	cmd += LTE.ser.addDoubleQuote(user);
	cmd +=",";
	cmd += LTE.ser.addDoubleQuote(passwd);
	LTE.ser.println(cmd);
	atResp res = LTE.ser.waitString(F("OK"));
	if(res.id==0)
	{
		cmd = "+QMTCONN: "+String(_client_id)+",0,0";
		res = LTE.ser.waitString(cmd);
		if(res.id==0)
			return true;
		/*else
			LTE.ser.waitString(F("+QMTSTAT:"));
		*/
	}
	return false;
}
bool Tony4G_MQTT::connected()
{
	bool ret= false;
	for(uint8_t i=0;i<3;i++)
	{
		LTE.ser.println("AT+QMTCONN?");
		String cmd =  "+QMTCONN: "+String(_client_id)+",3";
		atResp res = LTE.ser.waitString(cmd,5000);
		if(res.id==0)
		{
			ret = true;
			res = LTE.ser.waitString(F("OK"));
			return ret;
		}
	}
	return ret;
}
bool Tony4G_MQTT::close()
{
	bool ret= false;
	String cmd = "AT+QMTCLOSE=";
	cmd += String(_client_id);
	LTE.ser.println(cmd);
	cmd =  "+QMTCLOSE: "+String(_client_id)+",0";
	atResp res = LTE.ser.waitString(cmd,5000);
	if(res.id==0)
	{
		ret = true;
	}
	return ret;
}
bool Tony4G_MQTT::disconnect()
{
	bool ret= false;
	String cmd = "AT+QMTDISC=";
	cmd += String(_client_id);
	LTE.ser.println(cmd);
	cmd =  "+QMTDISC: "+String(_client_id)+",0";
	atResp res = LTE.ser.waitString(cmd,5000);
	if(res.id==0)
	{
		ret = true;
	}
	return ret;
}
bool Tony4G_MQTT::subScribe(String topic,uint8_t qos)
{
	bool ret= false;
	
	String cmd ="AT+QMTSUB="; 
	cmd += String(_client_id);
	cmd +=",";
	cmd += String(msgID);
	cmd +=",";
	cmd += LTE.ser.addDoubleQuote(topic);
	cmd +=",";
	cmd += String(qos);
	LTE.ser.println(cmd);
	atResp res = LTE.ser.waitString(F("OK"));
	if(res.id==0)
	{
		cmd = "+QMTSUB: "+String(_client_id)+","+String(msgID)+",0,"+String(qos);
		res = LTE.ser.waitString(cmd);
		if(res.id==0)
		{
			ret= true;	
		}
	}
	msgID++;
	//Serial.println(res.temp);
	return(ret);
}
uint8_t Tony4G_MQTT::available()
{ 
	uint8_t ret=0;
	LTE.ser.println(F("AT+QMTRECV?"));
	atResp res = LTE.ser.waitString(F("+QMTRECV: "));
	if(res.id==0)
	{
		//Serial.println(res.data);
		stringSplit sp(&res.data,',');
		if(sp.length()==6)
		{
			for(uint8_t i=0;i<5;i++)
			{
				ret += sp.at(i+1).toInt();
			}	
		}
	}
	return ret;
}
void Tony4G_MQTT::task()
{
	LTE.ser.println(F("AT+QMTRECV?"));
	atResp res = LTE.ser.waitString(F("+QMTRECV: "));
	if(res.id==0)
	{
		//Serial.println(res.data);
		stringSplit sp(&res.data,',');
		if(sp.length()==6)
		{
			for(uint8_t i=0;i<5;i++)
			{
				if(sp.at(i+1)=="1")
				{
					String cmd = "AT+QMTRECV="+String(_client_id)+","+String(i); 
					LTE.ser.println(cmd);
					res = LTE.ser.waitString(F("+QMTRECV: "));	
					if(res.id==0)
						Serial.println(res.data);
				}
			}	
		}
	}
	
}
bool Tony4G_MQTT::pub(String topic,uint8_t *payload,size_t len,uint8_t qos,uint8_t retain)
{
	bool ret=false;
	String cmd ="AT+QMTPUBEX="; 
	cmd += String(_client_id);
	cmd +=",";
	if(qos==0)
		cmd += "0";
	else
		cmd += String(msgID);
	cmd +=",";
	cmd += String(qos);
	cmd +=",";
	cmd += String(retain);
	cmd +=",";
	cmd += LTE.ser.addDoubleQuote(topic);
	cmd +=",";
	cmd += String(len);
	cmd += "\r";
	LTE.ser.print(cmd);
	
	//while(!LTE.ser.available()){}
	//String str = LTE.ser.readStringUntil('>');
	if(LTE.ser.waitGreaterThanMark(100))
	{
		LTE.ser.write(payload,len);
		atResp res = LTE.ser.waitString(F("+QMTPUBEX:"),3000);
		if(res.id==0)
		{
			stringSplit sp(&res.data,',');
			if(sp.at(2)=="0")
				ret=true;
		}
	}
	msgID++;
	return (ret);
}
bool Tony4G_MQTT::pub(String topic,String payload,uint8_t qos,uint8_t retain)
{
	if(payload.length()==0)
		payload=" ";
	return pub(topic,(uint8_t*)payload.c_str(),payload.length(),qos,retain);
}