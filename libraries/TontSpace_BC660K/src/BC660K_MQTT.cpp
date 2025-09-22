#include "BC660K_MQTT.h"

BC660K_MQTT NBIOT_MQTT;

BC660K_MQTT::BC660K_MQTT()
{
	_client_id = DEFAULT_TCP_CONNEC_ID;
	msgID=0;
	_pkt_timeout = DEFAULT_PKT_TIMEOUT;
	_retry_times = DEFAULT_RETRY_TIMES;
		
}
BC660K_MQTT::~BC660K_MQTT()
{
	
}
void BC660K_MQTT::defaultInit()
{
	Serial.print(F("MQTT EnableShowRecvlen: "));
	Serial.println(enableShowRecvlen()?"OK":"Fail");
	/*Serial.print(F("MQTT Set KeepAlive "));
	Serial.print(String(DEFAULT_KEEPALIVE)+" Sec: ");
	Serial.println(keepAlive()?"OK":"Fail");
	Serial.printf("MQTT Set TimeOut %d Sec , Retry %d Times : ",DEFAULT_PKT_TIMEOUT,DEFAULT_RETRY_TIMES);
	Serial.println(setTimeOut()?"OK":"Fail");
	*/
}
bool BC660K_MQTT::enableShowRecvlen(bool en)
{
	//AT+QMTCFG="showrecvlen",0,1
	String cmd = "AT+QMTCFG=\"showrecvlen\",";
	cmd += String(_client_id);
	cmd +=",";
	cmd += String(en);
	NBIOT.ser.println(cmd);
	atResp res = NBIOT.ser.waitString(F("OK"));
	if(res.id==0)
		return true;
	return false;
}
bool BC660K_MQTT::keepAlive(int timeSEC)
{
	//input 0-3600 , Default 120 sec, Set0:The client is not disconnected
	if((timeSEC<0)||(timeSEC>3600))
		return false;
	String cmd = "AT+QMTCFG=\"keepalive\",";
	cmd += String(_client_id);
	cmd +=",";
	cmd += String(timeSEC);
	NBIOT.ser.println(cmd);
	atResp res = NBIOT.ser.waitString(F("OK"));
	if(res.id==0)
		return true;
	return false;
}
bool BC660K_MQTT::setTimeOut(uint8_t pkt_timeout,uint8_t retry_times)
{
	//pkt_timeout Range: 1–60. Default value: 30. Unit: second.
	//Range: 0–10. Default value: 0
	if((pkt_timeout<1)||(pkt_timeout>60))
		return false;
	if((retry_times<=0)||(retry_times>10))
		return false;
	String cmd = "AT+QMTCFG=\"timeout\",";
	cmd += String(_client_id);
	cmd +=",";
	cmd += String(pkt_timeout);
	cmd +=",";
	cmd += String(retry_times);
	NBIOT.ser.println(cmd);
	atResp res = NBIOT.ser.waitString(F("OK"));
	if(res.id==0)
	{
		_pkt_timeout = pkt_timeout;
		_retry_times = retry_times;
		return true;
	}
	return false;
	
	
}
bool BC660K_MQTT::connectServer(String addr,uint16_t port)
{
	String cmd = "AT+QMTOPEN=";
	cmd += String(_client_id);
	cmd +=",";
	cmd += NBIOT.ser.addDoubleQuote(addr);
	cmd +=",";
	cmd += String(port);
	NBIOT.ser.println(cmd);
	atResp res = NBIOT.ser.waitString(F("OK"));
	if(res.id==0)
	{
		cmd = "+QMTOPEN: "+String(_client_id);
		res = NBIOT.ser.waitString(cmd,5000);
		if(res.id==0)
		{
			String temp = res.data;
			int index = temp.indexOf(',');
			int num = temp.substring(index+1).toInt();
			if(num==0)
				return true;
			else
			{
				Serial.println(temp);
				Serial.println("Close..");
				close();
			}
		}
		
	}
	//Serial.println(res.temp);
	return false;
	
}
bool BC660K_MQTT::close()
{
	bool ret= false;
	String cmd = "AT+QMTCLOSE=";
	cmd += String(_client_id);
	NBIOT.ser.println(cmd);
	cmd =  "+QMTCLOSE: "+String(_client_id)+",0";
	atResp res = NBIOT.ser.waitString(cmd,5000);
	if(res.id==0)
	{
		ret = true;
	}
	return ret;
}
bool BC660K_MQTT::login(String clientID,String user,String passwd)
{
	String cmd = "AT+QMTCONN=";
	cmd += String(_client_id);
	cmd +=",";
	cmd += NBIOT.ser.addDoubleQuote(clientID);
	if(user.length()>0)
	{
		cmd +=",";
		cmd += NBIOT.ser.addDoubleQuote(user);
	}
	if(passwd.length()>0)
	{
		cmd +=",";
		cmd += NBIOT.ser.addDoubleQuote(passwd);
	}
	NBIOT.ser.println(cmd);
	atResp res = NBIOT.ser.waitString(F("OK"),5000);
	if(res.id==0)
	{
		/*cmd = "+QMTCONN: "+String(_client_id)+",0,0";
		res = NBIOT.ser.waitString(cmd);
		if(res.id==0)
			return true;
		*/
		cmd = "+QMTCONN:";
		res = NBIOT.ser.waitString(cmd,getTimeOUT());
		if(res.id==0)
		{
			cmd = String(_client_id)+",0";
			if(res.data.indexOf(cmd)!=-1)
				return true;
		}
	}
	return false;
}
bool BC660K_MQTT::connected()
{
	bool ret= false;
	for(uint8_t i=0;i<3;i++)
	{
		NBIOT.ser.println("AT+QMTCONN?");
		String cmd[2]; 
		cmd[0]=  "+QMTCONN: ";//+String(_client_id)+",3";
		cmd[1]=  "OK";
		atResp res = NBIOT.ser.waitString(cmd,2,5000);
		if(res.id==0)
		{
			String strcmp = String(_client_id)+",3";
			if(res.data.indexOf(strcmp)!=-1)
			{
				ret = true;
				res = NBIOT.ser.waitString(F("OK"));
			}
			else
				ret = false;
			return ret;
		}
		if(res.id==1)
			return ret;
	}
	return ret;
}
bool BC660K_MQTT::disconnect()
{
	bool ret= false;
	String cmd = "AT+QMTDISC=";
	cmd += String(_client_id);
	NBIOT.ser.println(cmd);
	cmd =  "+QMTDISC: "+String(_client_id)+",0";
	atResp res = NBIOT.ser.waitString(cmd,5000);
	if(res.id==0)
	{
		ret = true;
	}
	return ret;
}
bool BC660K_MQTT::subScribe(String topic,uint8_t qos)
{
	bool ret= false;
	if(msgID==0) 
		msgID++;
	String cmd ="AT+QMTSUB="; 
	cmd += String(_client_id);
	cmd +=",";
	cmd += String(msgID);
	cmd +=",";
	cmd += NBIOT.ser.addDoubleQuote(topic);
	cmd +=",";
	cmd += String(qos);
	/*Serial.println();
	Serial.println(cmd);
	Serial.println();
	*/
	NBIOT.ser.println(cmd);
	atResp res = NBIOT.ser.waitString(F("OK"),3000);
	if(res.id==0)
	{
		cmd = "+QMTSUB:";//+String(_client_id)+","+String(msgID)+",0,"+String(qos);
		res = NBIOT.ser.waitString(cmd,getTimeOUT());
		if(res.id==0)
		{
			String strcmp = String(_client_id)+","+String(msgID)+",0,"+String(qos);
			if(res.data.indexOf(strcmp)!=-1)
			{
				ret= true;
			}				
		}
		else
		{
			//Serial.println("\r\nMQTT SUB Not Resp +QMTSUB ERR");
			//Serial.println(res.data);
			//Serial.println(res.temp);
		}
	}
	else
	{
		//Serial.println("\r\nMQTT SUB Not Resp :OK");
		//Serial.println(res.data);
		//Serial.println(res.temp);
	}
	msgID++;
	//Serial.println("NotOK: "+res.temp);
	return(ret);
}
unsigned long BC660K_MQTT::getTimeOUT()
{
	return (_pkt_timeout*(_retry_times + 1))*1000;
}
bool BC660K_MQTT::pub(String topic,uint8_t *payload,size_t len,uint8_t qos,uint8_t retain)
{
	bool ret=false;
	if(msgID==0) 
		msgID++;
	String cmd ="AT+QMTPUB=";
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
	cmd += topic;
	cmd +=",";
	cmd += String(len);
	
	NBIOT.ser.flush();
	NBIOT.ser.flushTx();
	NBIOT.ser.println(cmd);
	
	if(NBIOT.ser.waitGreaterThanMark(500))
	{
		NBIOT.ser.write(payload,len);
		//+QMTPUB: 0,2,0
		atResp res = NBIOT.ser.waitString(F("+QMTPUB:"),getTimeOUT()+10);
		if(res.id==0)
		{
			uint16_t msgID_ = msgID;
			if(qos==0)
				msgID_=0;
			
			
			String strcmp = String(_client_id)+","+String(msgID_)+",0";
			if(res.data.indexOf(strcmp)!=-1)
			{
				ret = true;
			}
		}
	}
	msgID++;
	return ret;
}
bool BC660K_MQTT::pub(String topic,String payload,uint8_t qos,uint8_t retain)
{
	if(payload.length()==0)
		payload=" ";
	return pub(topic,(uint8_t*)payload.c_str(),payload.length(),qos,retain);
}