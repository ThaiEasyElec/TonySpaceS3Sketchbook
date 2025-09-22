#include "BC660K_SSL.h"

BC660K_SSL ssl;
BC660K_SSL::BC660K_SSL()
{
	
}
void BC660K_SSL::setContextid(uint8_t id)
{
	cont_id = id;
}
void BC660K_SSL::setConnectID(uint8_t id)
{
	connect_id = id;
}
bool BC660K_SSL::setSecLevel(uint8_t level)
{
	String cmd = "AT+QSSLCFG=";
	cmd += String(cont_id);
	cmd += ",";
	cmd += String(connect_id);
	cmd += ",\"seclevel\",";
	cmd += String(level);
	NBIOT.ser.println(cmd);
	atResp res = NBIOT.ser.waitString(F("OK"));
	if(res.id==0)
		return true;
	return false;
}
bool BC660K_SSL::setCert(String cert_type,char *data)
{
	String cmd = "AT+QSSLCFG=";
	cmd += String(cont_id);
	cmd += ",";
	cmd += String(connect_id);
	cmd += ",\""+cert_type+"\"";
	//Serial.println(cmd);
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
	NBIOT.ser.write(0x1A); //CTRL+Z
	atResp res = NBIOT.ser.waitString(F("+QSSLCFG:"));
	if(res.id==0)
	{
		res = NBIOT.ser.waitString(F("OK"));
		if(res.id==0)
			return true;
	}
	return false;
	
}
