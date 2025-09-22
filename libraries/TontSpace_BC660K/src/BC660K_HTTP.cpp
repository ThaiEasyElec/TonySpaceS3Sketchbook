#include "BC660K_HTTP.h"



BC660K_HTTPS::BC660K_HTTPS()
{
	
}
bool BC660K_HTTPS::setContextid(uint8_t id)
{
	cont_id = id;
	String cmd = "AT+QHTTPCFG=\"contextid\",";
	cmd += String(cont_id);
	NBIOT.ser.println(cmd);
	atResp res = NBIOT.ser.waitString(F("OK"));
	if(res.id==0)
		return true;
	return false;
}
bool BC660K_HTTPS::enableSetSSL(uint8_t connectID)
{
	String cmd = "AT+QHTTPCFG=\"ssl\",";
	cmd += String(cont_id);
	cmd += ",";
	cmd += String(cont_id);
	NBIOT.ser.println(connectID);
	atResp res = NBIOT.ser.waitString(F("OK"));
	if(res.id==0)
		return true;
	return false;
}
bool BC660K_HTTPS::customHeader(bool en)
{
	String cmd = "AT+QHTTPCFG=\"requestheader\",";
	cmd += String(en);
	NBIOT.ser.println(cmd);
	atResp res = NBIOT.ser.waitString(F("OK"));
	if(res.id==0)
		return true;
	return false;
}
bool BC660K_HTTPS::enableRespHeader(bool EN)
{
	String cmd = "AT+QHTTPCFG=\"responseheader\",";
	cmd += String(EN);
	NBIOT.ser.println(cmd);
	atResp res = NBIOT.ser.waitString(F("OK"));
	if(res.id==0)
		return true;
	return false;
}
bool BC660K_HTTPS::setURL(String url,uint16_t tout)
{
	String str;
	atResp res;
	str = "AT+QHTTPURL="+String(url.length())+","+String(tout);
	NBIOT.ser.println(str);
	bool flag = false;
	for(uint8_t i=0;i<100;i++)
	{
		while(NBIOT.ser.available())
		{
			char c = NBIOT.ser.read();
			if(c == '>')
			{
				flag = true;
				break;
			}
		}
		delay(20);
	}	
	if(flag)
	{
		NBIOT.ser.print(url);
	    res = NBIOT.ser.waitString("OK",2000);
		if(res.id==0)
			return true;
	}
	return false;
}

uint16_t BC660K_HTTPS::get(uint16_t tout)
{
	ContentLength=0;
	readFinish = false;
	uint16_t httpCode = 0;
	String str;
	atResp res;
	str = "AT+QHTTPGET="+String(tout);
	NBIOT.ser.println(str);
	res = NBIOT.ser.waitString("OK",tout*1000);
	
	if(res.id==0)
	{
		//Serial.println("Get OK");
		res = NBIOT.ser.waitString("+QHTTPGET",tout*1000);
		if(res.id==0)
		{
			int index = res.data.indexOf(" ");
			str = res.data.substring(index+1);
			stringSplit sp(&str,',');
			uint8_t len = sp.length();
			if(len ==255)
			{
				httpCode = str.toInt();
			}
			if(len>=2)
			{
				if(sp.at(0)=="0")
				{
					httpCode = sp.at(1).toInt();
				}
			}
			if(len>2)
			{
				ContentLength = sp.at(2).toInt();
			}
		}
	}
	/*else
	{
		Serial.println("Not OK");
		Serial.println(res.data);
		Serial.println(res.temp);
	}
	*/
	return httpCode;
}
uint16_t BC660K_HTTPS::post(String data,uint16_t tout)
{
	ContentLength=0;
	uint16_t httpCode = 0;
	String str;
	atResp res;
	str = "AT+QHTTPPOST=" + String(data.length());
	str += ","+String(tout);
	str += ","+String(tout);
	NBIOT.ser.println(str);
	bool flag = false;
	for(uint8_t i=0;i<100;i++)
	{
		while(NBIOT.ser.available())
		{
			char c = NBIOT.ser.read();
			if(c == '>')
			{
				flag = true;
				break;
			}
		}
		delay(20);
	}	
	if(flag)
	{
		NBIOT.ser.print(data);
		 res = NBIOT.ser.waitString("OK",2000);
		if(res.id==0)
		{
			 res = NBIOT.ser.waitString("+QHTTPPOST:",20000);
			 if(res.id==0)
			 {
				 int index1 = res.data.indexOf(",");
				 int index2 = res.data.indexOf(",",index1+1);
				 if(index2!=-1)
					httpCode = res.data.substring(index1+1).toInt();
				 else
				 {
					httpCode = res.data.substring(index1+1,index2).toInt();
					ContentLength = res.data.substring(index2+1).toInt();
				 }
				 return httpCode;
			 }
		}	
	}
	return false;
}
int BC660K_HTTPS::readData(uint8_t *buffer,size_t sizeBuf)
{
	//AT+QHTTPREAD=1000
	static int cntErr = 0;
	static int remain_Size;
	String str;
	atResp res;
	str = "AT+QHTTPREAD="+String(sizeBuf);
	NBIOT.ser.println(str);
	String resp[3]={"+QHTTPREAD","ERROR","OK"};
	res = NBIOT.ser.waitString(resp,3,1000);
	if(res.id == 0)
	{
		cntErr = 0;
		int index = res.data.indexOf(' ');
		String str = res.data.substring(index+1);
		stringSplit sp(&str,',');
		int actual_Size = sp.at(0).toInt();
		remain_Size = sp.at(1).toInt();
		//Serial.println("\r\n/////////////");
		//Serial.println("actual_Size: "+String(actual_Size));
		//Serial.println("remain_Size: "+String(remain_Size));
		while(NBIOT.ser.available()< actual_Size){}
		
		size_t r = NBIOT.ser.readBytes(buffer,actual_Size);
		res = NBIOT.ser.waitString("OK",2000);
		if(res.id==0)
		{
			if(actual_Size != sizeBuf)
			{
				delay(actual_Size+sizeBuf+500);
			}
			//delay(10);
			readFinish = false;
			return(actual_Size);
		}
	}
	else if(res.id == 1)
	{
		cntErr++;
		delay(200);
		if(remain_Size==0)
		{
			readFinish = true;
			return HTTP_READ_FINISH;
		}
		else if(cntErr>50)
		{
			Serial.println("\r\n....HTTP Error...");
			if(remain_Size==0)
			{
				readFinish = true;
				return HTTP_READ_FAIL;
			}
		}
		else
			return 0;
	}
	readFinish = true;
	return(0);
}















