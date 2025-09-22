#include "TontSpace_BC660K.h"

BC660K NBIOT;
#define TASK_DELAY(x)	vTaskDelay(pdMS_TO_TICKS(x)); 

void moduleRestart_(void){}

void moduleReady()
{
	Serial.println(F("\r\nBC660K Module is Ready"));
	Serial.print(F("Close Echo: "));
	Serial.println(NBIOT.echo(false)?"OK":"Fail");
	Serial.print(F("Disable Sleep Mode: "));
	Serial.println(NBIOT.sleepMode(SLEEP_DISABLE)?"OK":"Fail");
	Serial.print(F("Set DNS: "));
	Serial.println(NBIOT.setDNS()?"OK":"Fail");
	//Serial.print(F("LED Mode OFF: "));
	//Serial.println(NBIOT.LEDMode(false)?"OK":"Fail");

	NBIOT.modRDY = true;
	//LTE.moduleRestart();
	//(*moduleRestart)();
}



BC660K::BC660K()
{
	powerPin_=-1;
	ser.moduleReady=moduleReady;
	modRDY = false;
	_contxtID = DEFAULT_CONTEXT_ID;
}
BC660K::~BC660K()
{
	
}
void BC660K::setSlot(uint8_t slot)
{
	uint8_t powerPin = getPinIO[slot];
	if(slot==SLOT1 || slot==SLOT1_U || slot==SLOT2 || slot==SLOT2_U || slot==SLOT3 || slot==SLOT3_U)
	{
		init(16,15,powerPin,1,115200); 
		//init(TX2,RX2,powerPin,2,115200);
	}
	else if(slot==SLOT4 || slot==SLOT4_U || slot==SLOT5 || slot==SLOT5_U || slot==SLOT6 || slot==SLOT6_U)
	{
		init(TX2,RX2,powerPin,2,115200);
		//init(TX1,RX1,powerPin,1,115200);
	}
}
void BC660K::init(int tx,int rx,int powerPin,uint8_t serCH,unsigned long Baud)
{
	powerPin_ = powerPin;
	if(powerPin_!=-1)
	{
		Tony.pinMode(powerPin_,OUTPUT);
		Tony.digitalWrite(powerPin_,LOW);
	}
	ser.init(tx,rx,Baud,serCH);
} 
void BC660K::power(uint8_t onoff)
{
	if(powerPin_==-1)
		return;
	Tony.digitalWrite(powerPin_,onoff);
	if(onoff==POWER_OFF)
		modRDY = false;
}
void BC660K::reset()
{
	if(powerPin_==-1)
		return;
	modRDY = false;
	Tony.digitalWrite(powerPin_,POWER_OFF);
	TASK_DELAY(250);
	Tony.digitalWrite(powerPin_,POWER_ON);
}
bool BC660K::moduleIsReady()
{
	ser.readLTETask();
	return modRDY;
}
bool BC660K::echo(bool onoff)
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
bool BC660K::sleepMode(uint8_t mode)
{
	ser.print("AT+QSCLK=");
	ser.println(String(mode));
	atResp res = ser.waitString(F("OK"));
	if(res.id==0)
		return(true);
	return(false);
}
bool BC660K::setDNS(String addr1,String addr2)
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
bool BC660K::getSimStatus()
{
	for(uint8_t i=0;i<5;i++)
	{
		ser.println(F("AT+CPIN?"));
		String strRet[2] = {"+CME ERROR:","+CPIN: READY"};
		atResp res = ser.waitString(strRet,2);
		if(res.id==1)
		{
			res = ser.waitString(F("OK"));
			return true;
		}
		TASK_DELAY(1000);
	}
	return false;
}
String BC660K::getIMSI()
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
String BC660K::getIMEI()
{
	static String strimei="";
	if(strimei.length()==0)
	{
		atResp res;
		ser.println(F("AT+CGSN=1 "));
		
		//+CGSN: 863663061003324
		//OK
		res = ser.waitString(F("+CGSN:"));
		if(res.id==0)
		{
			int indx = res.data.indexOf(" ");
			strimei = res.data.substring(indx+1);
			res = ser.waitString(F("OK"));
		}
	}
	
	return (strimei);
}
String BC660K::getICCID()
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

bool BC660K::getNetworkRegis()
{
	bool ret = false;
	ser.println(F("AT+CEREG?"));
	atResp res = ser.waitString(F("+CEREG:"));
	//Serial.println(res.data);
	if(res.id==0)
	{
		if(res.data.indexOf("0,1")!=-1)
			ret = true;
	}
	ser.waitString(F("OK"));
	return ret;
}
bool BC660K::LEDMode(bool onoff)
{
	//AT+QLEDMODE=1
	ser.print(F("AT+QLEDMODE="));
	ser.println(onoff);
	atResp res = ser.waitString(F("OK"));
	if(res.id==0)
		return(true);
	return(false);
}
String BC660K::cmdCOPS()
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

String BC660K::getOperator()
{
	for(uint8_t i=0;i<5;i++)
	{
		String str = cmdCOPS();
		if(str.length()>1)
		{
			//Serial.println(str);
			int indx1 = str.indexOf("\"");
			int indx2 = str.indexOf("\"",indx1+1);
			return str.substring(indx1+1,indx2);
		}
		TASK_DELAY(200);
	}
	return("");
}
int BC660K::getSignal()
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
		TASK_DELAY(500);
		//vTaskDelay(pdMS_TO_TICKS(500)); 
		//delay(500);
	}
	return(-1);
}
uint8_t BC660K::getSignalPercen()
{
	int rssi = getSignal();
	if(rssi==-1)
		return 0;
	return map(rssi,0,31,0,100);
}
bool BC660K::PSAttach(bool onoff)
{
	ser.print(F("AT+CGATT="));
	ser.println(onoff);
	String strRet[2] = {"OK","+IP"};
	atResp res = ser.waitString(strRet,2);
	if(res.id>=0)
		return(true);
	return(false);
}
String BC660K::getIpAddress()
{
	String str="";
	ser.println(F("AT+CGPADDR?"));
	atResp res = ser.waitString(F("+CGPADDR:"));
	if(res.id==0)
	{
		//+CGPADDR: 0,"10.14.15.98"
		int indx1 = res.data.indexOf("\"");
		int indx2 = res.data.indexOf("\"",indx1+1);
		str = res.data.substring(indx1+1,indx2);
		ser.waitString(F("OK"));
	}
	return str;
}
String BC660K::ping(String addr)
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
String BC660K::setNTP(String server,uint16_t port,bool save)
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
		res = ser.waitString(F("+QNTP: 0"),1000*5);
		if(res.id==0)
		{
			int indx1 = res.data.indexOf("\"");
			int indx2 = res.data.indexOf("\"",indx1+1);
			return res.data.substring(indx1+1,indx2);
		}
	}
	return("");
}
String BC660K::getTime()
{
	String str="";
	ser.println(F("AT+CCLK?"));
	atResp res = ser.waitString(F("+CCLK:"));
	if(res.id==0)
	{
		int indx1 = res.data.indexOf(" ");
		//int indx2 = res.data.indexOf("\"",indx1+1);
		str = res.data.substring(indx1+1);
		ser.waitString(F("OK"));
	}
	return str;
}