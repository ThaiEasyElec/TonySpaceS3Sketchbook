
#ifndef TonySpaceS3_ARDUINO_IO_h
#define TonySpaceS3_ARDUINO_IO_h

#include "arduino.h"
#include "TonySpaceS3_Pins.h"



class Tony_ARDUINO_IO 
{
public:
	Tony_ARDUINO_IO();
	void pinmode(uint8_t pin , uint8_t mode);
	void digitalwrite(uint8_t pin , uint8_t state);
	bool digitalread(uint8_t pin);
	void analogwrite(uint8_t pin,uint8_t value);
private:
};

extern Tony_ARDUINO_IO realIO;
#endif





















