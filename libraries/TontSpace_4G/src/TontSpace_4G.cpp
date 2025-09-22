
#include "TontSpace_4G.h"

Tony4G LTE;
void moduleReady();

Tony4G::Tony4G()
{
	ser.moduleReady=moduleReady;
	_contxtID = DEFAULT_CONTEXT_ID;
	modRDY = false;
}
Tony4G::~Tony4G()
{
}
void Tony4G::setSlot(uint8_t slot)
{
	if(slot>=SLOT1&&slot<=SLOT6_U)
	{
		powerPin = getPinIO[slot];
		Tony.pinMode(powerPin,OUTPUT);
		ser.setSlot(slot,115200);
	}
}
void Tony4G::powerOn(bool onoff)
{
	Tony.digitalWrite(powerPin,onoff);
}
void Tony4G::reset()
{
	Tony.digitalWrite(powerPin,LOW);
	delay(250);
	Tony.digitalWrite(powerPin,HIGH);
	delay(250);
}
void moduleReady()
{
	Serial.println(F("\r\n4G LTE Module is Ready"));
	Serial.print(F("Close Echo: "));
	Serial.println(LTE.echo(false)?"OK":"Fail");
	Serial.print(F("Automatic TimeZone: "));
	Serial.println(LTE.autoTimeZone(1)?"OK":"Fail");
	
	LTE.modRDY = true;
}
bool Tony4G::echo(bool onoff)
{
	if(onoff)
		ser.println(F("ATE1"));
	else
		ser.println(F("ATE0"));
	atResp res = ser.waitString(F("OK"));
	if(res.id==0)
		return(true);
	return(false);
}
bool Tony4G::getSimStatus()
{
	//+CME ERROR: 10
	//+CPIN: READY
	bool ret=false;
	ser.println(F("AT+CPIN?"));
	String strRet[2] = {"+CME ERROR:","+CPIN: READY"};
	atResp res = ser.waitString(strRet,2);
	if(res.id==1)
	{
		res = ser.waitString(F("OK"));
		ret=true;
	}
	return ret;
}
String Tony4G::getIMSI()
{
	static String strimsi="";
	if(strimsi.length()==0)
	{
		for(uint8_t i=0;i<5;i++)
		{
			ser.println(F("AT+CIMI"));
			atResp res = ser.waitString(F("OK"));
			if(res.id==0)
			{
				
				String str = res.temp.substring(0,res.temp.length()-2);
				strimsi="";
				for(uint8_t i=0;i<str.length();i++)
				{
					if((str[i]>='0')&&(str[i]<='9'))
						strimsi += str[i]; 
				}
				return(strimsi);
			}
		}
	}
	return(strimsi);
}
String Tony4G::getIMEI()
{
	static String strimei="";
	if(strimei.length()==0)
	{
		atResp res;
		ser.println(F("AT+GSN"));
		res = ser.waitString(F("OK"));
		if(res.id==0)
		{
			String str = res.temp.substring(0,res.temp.length()-2);
			strimei= "";
			for(uint8_t i=0;i<str.length();i++)
			{
				if((str[i]>='0')&&(str[i]<='9'))
					strimei += str[i]; 
			}
		}
	}
	return (strimei);
}
String Tony4G::getICCID()
{
	ser.println(F("AT+QCCID"));
	atResp res = ser.waitString(F("+QCCID:"));
	if(res.id==0)
	{
		int indx = res.data.indexOf(" ");
		String str= res.data.substring(indx+1,res.data.length()-1);
		res = ser.waitString(F("OK"));
		String str2="";
		for(uint8_t i=0;i<str.length();i++)
		{
			if((str[i]>='0')&&(str[i]<='9'))
				str2 += str[i]; 
		}
		
		return(str2);
	}
	return("");
}
bool Tony4G::getNetworkRegis()
{
	bool ret = false;
	ser.println(F("AT+CREG?"));
	atResp res = ser.waitString(F("+CREG:"));
	if(res.id==0)
	{
		if(res.data.indexOf(",1")!=-1)
			ret = true;
	}
	ser.waitString(F("OK"));
	return ret;
}
String Tony4G::cmdCOPS()
{
	String str="";
	ser.println(F("AT+COPS?"));
	atResp res = ser.waitString(F("+COPS:"));
	if(res.id==0)
	{
		str = res.data;
	}
	ser.waitString(F("OK"));
	return(str);
}
String Tony4G::getOperator()
{
	for(uint8_t i=0;i<5;i++)
	{
		String str = cmdCOPS();
		if(str.length()>1)
		{
			int indx1 = str.indexOf("\"");
			int indx2 = str.indexOf("\"",indx1+1);
			return str.substring(indx1+1,indx2);
		}
	}
	return("");
}
String Tony4G::getAccessTech()
{
	for(uint8_t i=0;i<5;i++)
	{
		String str = cmdCOPS();
		if(str.length()>1)
		{
			int indx1 = str.indexOf("\"");
			int indx2 = str.indexOf("\"",indx1+1);
			int tech = str.substring(indx2+2).toInt();
			String str="";
			switch(tech)
			{
				case 0:
					str = "GSM";
				break;
				case 2:
					str = "UTRAN";
				break;
				case 3:
					str = "GSM W/EGPRS";
				break;
				case 4:
					str = "UTRAN W/HSDPA";
				break;
				case 5:
					str = "UTRAN W/HSDPA and HSUPA";
				break;
				case 6:
					str = "UTRAN W/HSDPA and HSUPA";
				break;
				case 7:
					str = "E-UTRAN";
				break;
				case 100:
					str = "CDMA";
				break;
			}
			return(str);
		}
	}
	return("");
}
String Tony4G::getNetworkInfo()
{
	String str="";
	ser.println(F("AT+QNWINFO"));
	atResp res = ser.waitString(F("+QNWINFO:"));
	if(res.id==0)
	{
		int indx = res.data.indexOf(" ");
		str = res.data.substring(indx+1);
		ser.waitString(F("OK"));
		return str;
	}
	return str;
}
int Tony4G::getSignal()
{
	for(uint8_t i=0;i<20;i++)
	{
		ser.println(F("AT+CSQ"));
		atResp res = ser.waitString(F("+CSQ:"));
		if(res.id==0)
		{
			int indx1 = res.data.indexOf(" ");
			int indx2 = res.data.indexOf(",");
			int sig = res.data.substring(indx1+1,indx2).toInt();
			ser.waitString(F("OK"));
			if(sig!=99)
				return (sig);
		}
		delay(500);
	}
	return(-1);
}
bool Tony4G::setAPN(String apn,String user,String passwd,uint8_t contxtID,uint8_t contextType,uint8_t authen)
{
	_contxtID = contxtID;
	String cmd= "AT+QICSGP=";
	cmd += String(contxtID);
	cmd +=",";
	cmd += String(contextType);
	cmd +=",";
	cmd += ser.addDoubleQuote(apn);
	cmd +=",";
	cmd += ser.addDoubleQuote(user);
	cmd +=",";
	cmd += ser.addDoubleQuote(passwd);
	cmd +=",";
	cmd += String(authen);
	
	ser.println(cmd);
	atResp res = ser.waitString(F("OK"));
	if(res.id==0)
	{
		return true;
	}
	return false;
}
bool Tony4G::activateNet(uint8_t contxtID )
{
	String cmd= "AT+QIACT=";
	cmd += String(contxtID);
	ser.println(cmd);
	atResp res = ser.waitString(F("OK"),1000*10);
	if(res.id==0)
	{
		return true;
	}
	return false;
}
bool Tony4G::deactivateNet(uint8_t contxtID)
{
	String cmd= "AT+QIDEACT=";
	cmd += String(contxtID);
	ser.println(cmd);
	atResp res = ser.waitString(F("OK"),1000*10);
	if(res.id==0)
	{
		return true;
	}
	return false;
}
String Tony4G::getIpAddress()
{
	String str="";
	ser.println(F("AT+QIACT?"));
	String strres[2]={"OK","+QIACT:"};
	atResp res = ser.waitString(strres,2);	
	if(res.id==1)
	{
		int indx1 = res.data.indexOf("\"");
		int indx2 = res.data.indexOf("\"",indx1+1);
		str = res.data.substring(indx1+1,indx2);
		ser.waitString(F("OK"));
	}
	return str;	
} 
bool Tony4G::connectInternet(String apn,String user,String passwd)
{
	if(setAPN(apn,user,passwd))
	{
		if(activateNet())
			return(true);
	}
	return(false);
}
bool Tony4G::internetConnected()
{
	String str = getIpAddress();
	if(str.length()>1)
		return true;
	return false;
}
bool Tony4G::autoTimeZone(uint8_t mode)
{
	ser.print(F("AT+CTZU="));
	ser.println(mode);
	atResp res = ser.waitString(F("OK"));
	if(res.id==0)
		return true;
	return false;
}
String Tony4G::getTime()
{
	String str="";
	ser.println(F("AT+CCLK?"));
	atResp res = ser.waitString(F("+CCLK:"));
	if(res.id==0)
	{
		int indx1 = res.data.indexOf("\"");
		int indx2 = res.data.indexOf("\"",indx1+1);
		str = res.data.substring(indx1+1,indx2);
		ser.waitString(F("OK"));
	}
	return str;
}
String Tony4G::setNTP(String server,uint16_t port,bool save)
{
	String cmd = "AT+QNTP=";
	cmd += String(_contxtID);
	cmd +=",";
	cmd += ser.addDoubleQuote(server);
	cmd +=",";
	cmd += String(port);
	cmd +=",";
	cmd += String(save);
	ser.println(cmd);
	atResp res = ser.waitString(F("OK"));
	if(res.id==0)
	{
		res = ser.waitString(F("+QNTP: 0"));
		if(res.id==0)
		{
			int indx1 = res.data.indexOf("\"");
			int indx2 = res.data.indexOf("\"",indx1+1);
			return res.data.substring(indx1+1,indx2);
		}
	}
	return("");
}
bool Tony4G::setDNS(String addr1,String addr2)
{
	String cmd = "AT+QIDNSCFG=";
	cmd += String(_contxtID);
	cmd +=",";
	cmd += ser.addDoubleQuote(addr1);
	cmd +=",";
	cmd += ser.addDoubleQuote(addr2);
	ser.println(cmd);
	atResp res = ser.waitString(F("OK"));
	if(res.id==0)
	{
		return true;
	}
	return false;
}
String Tony4G::ping(String addr)
{
	//AT+QPING=1,"cloudmqtt.com",4,4
	String str="";
	String cmd = "AT+QPING=";
	cmd += String(_contxtID);
	cmd +=",";
	cmd += ser.addDoubleQuote(addr);
	ser.println(cmd);
	atResp res = ser.waitString(F("OK"));
	if(res.id==0)
	{
		for(uint8_t i=0;i<5;i++)
		{
			res = ser.waitString(F("+QPING: 0"));
			if(res.id==0)
			{
				str += res.data+"\r\n";
			}
			else 
				return("");
		}
	}
	return str;
}