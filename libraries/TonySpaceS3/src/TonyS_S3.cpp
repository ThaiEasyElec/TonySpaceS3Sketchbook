#include "TonyS_S3.h"

#if !defined(NO_GLOBAL_INSTANCES) && !defined(NO_GLOBAL_SERIAL)
TonyS_S3 Tony;
#endif

#define R_PINMODE(x,y) pinMode(x,y)

TonyS_S3::TonyS_S3()
{
	strBoardMod = "PROS3";
}
void TonyS_S3 :: begin()
{
	
	realIO.pinmode(POWER_PIN,OUTPUT);
	realIO.pinmode(RESET_EXTENSION_PORT,OUTPUT);
	
	onPower();
	delay(500);
	Wire.begin();	 
	Serial.begin(115200);
	Serial.println(F("\r\n#### Board TonyPROS3 ###"));
	Serial.print(F("IOExpander: "));
	Serial.println(expio.begin()?"OK":"FAIL");
	Serial.print(F("Onboard RTC: "));
	Serial.println(expio.deviceAvailable(RTC_ADDR)?"OK":"FAIL");
}
String TonyS_S3::boardModel()
{
	return strBoardMod;
}
void TonyS_S3::onPower()
{
	realIO.digitalwrite(POWER_PIN,HIGH);
}
void TonyS_S3::offPower()
{
	realIO.digitalwrite(POWER_PIN,LOW);
}
void TonyS_S3::pinMode(uint8_t pin , uint8_t mode)
{
	if(pin<100)
		realIO.pinmode(pin,mode);
	else
		expio.pinmode(pin,mode);
}
void TonyS_S3::digitalWrite(uint8_t pin , uint8_t value)
{
	if(pin<100)
		realIO.digitalwrite(pin,value);
	else
		expio.digitalwrite(pin,value);
}
bool TonyS_S3::digitalRead(uint8_t pin)
{
	bool ret=false;
	if(pin<100)
		ret=realIO.digitalread(pin);
	else
		ret=expio.digitalread(pin);
	return ret;
} 
void TonyS_S3::analogWrite(uint8_t pin,uint8_t value)
{
	if(pin<100)
		realIO.analogwrite(pin,value);
	else
		expio.analogwrite(pin,value);
}
void TonyS_S3::analogWriteFrequency(uint16_t freq)
{
	expio.analogwritefrequency(freq);
}
int TonyS_S3::analogRead(uint8_t pin)
{
	return expio.analogread(pin);
}
void TonyS_S3::analogReadResolution(uint8_t value)
{
	expio.analogreadresolution(value);
}
