#ifndef TonyS_X1_h
#define TonyS_X1_h

#include <Wire.h>
#include <SPI.h>
#include "Arduino.h"
#include "Onboard/TonySpaceS3_EXP_IO.h"
#include "Onboard/TonySpaceS3_Pins.h"
#include "Onboard/TonySpaceS3_ARDUINO_IO.h"
#include "Onboard/TonySpaceS3_EXP_Serial.h"
#include "Onboard/RTClib/RTClib.h"

#define RTC_ADDR 0x68

class TonyS_S3
{
public:
	TonyS_S3();
	void begin();
	String boardModel();
	void onPower(); // On power on board
	void offPower(); // Off power on board
	void pinMode(uint8_t pin , uint8_t mode);
	void digitalWrite(uint8_t pin , uint8_t value);
	bool digitalRead(uint8_t pin);
	void analogWrite(uint8_t pin,uint8_t value);
	void analogWriteFrequency(uint16_t freq);
	int  analogRead(uint8_t pin);
	void analogReadResolution(uint8_t value);

private:
	private:
		String strBoardMod;
};

#if !defined(NO_GLOBAL_INSTANCES) && !defined(NO_GLOBAL_SERIAL)
extern TonyS_S3 Tony;
#endif
#endif





















