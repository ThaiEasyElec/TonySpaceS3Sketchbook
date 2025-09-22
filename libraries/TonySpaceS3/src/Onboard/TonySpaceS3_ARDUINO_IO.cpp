#include "TonySpaceS3_ARDUINO_IO.h"

Tony_ARDUINO_IO realIO;

Tony_ARDUINO_IO::Tony_ARDUINO_IO()
{
	
}
void Tony_ARDUINO_IO::pinmode(uint8_t pin , uint8_t mode)
{
	pinMode(pin,mode);
}
void Tony_ARDUINO_IO::digitalwrite(uint8_t pin , uint8_t state)
{
	digitalWrite(pin,state);
}
bool Tony_ARDUINO_IO::digitalread(uint8_t pin)
{
	 return digitalRead(pin);
}
void Tony_ARDUINO_IO::analogwrite(uint8_t pin,uint8_t value)
{
	analogWrite(pin,value);
}

