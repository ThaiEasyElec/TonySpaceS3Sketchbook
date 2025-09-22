#include "TontSpace_4G_GNSS.h"

Tony4G_GNSS LTE_GNSS;


Tony4G_GNSS::Tony4G_GNSS()
{
	
}
Tony4G_GNSS::~Tony4G_GNSS()
{
	
}
bool Tony4G_GNSS::turnOn(bool onoff)
{
	String cmd="";
	if(onoff)
	{
		cmd = "AT+QGPS=1";
	}
	else
	{
		cmd = "AT+QGPSEND";
	}
	LTE.ser.println(cmd);
	atResp res = LTE.ser.waitString(F("OK"));
	if(res.id==0)
	{
		return true;
	}
	return false;
}
String Tony4G_GNSS::getLocation(void)
{
	LTE.ser.println(F("AT+QGPSLOC=2"));
	String strwait[2]={F("+QGPSLOC:"),F("+CME ERROR:")};
	atResp res = LTE.ser.waitString(strwait,2);
	if(res.id==0)
	{
		//+QGPSLOC: 081835.0,13.84007,100.54230,0.5,8.0,2,173.05,0.0,0.0,250523,09
		stringSplit sp(&res.data,',');
		LTE.ser.waitString(F("OK"));
		Latitude = sp.at(1);
		Longitude= sp.at(2);
	}
	else if(res.id==1)
	{
		if(res.data.indexOf("516")!=-1)
		{
			//Serial.println("Location Not Fix");
			Latitude = "0";
			Longitude= "0";
		}
	}
	return(Latitude+","+Longitude);
}