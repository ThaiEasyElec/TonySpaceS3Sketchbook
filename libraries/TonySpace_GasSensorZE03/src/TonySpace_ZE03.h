
#ifndef TonySpace_ZE03_h
#define TonySpace_ZE03_h

#include "Arduino.h"
#include "Wire.h"
#include <Stream.h>
#include "TonyS_S3.h"
#include <stdlib.h>
#include <stdio.h>

#define SERIAL_ZE03_SIZE_RX 	128
#define SERIAL_ZE03_BAUD 		9600
#define ZE03_READ_TOUT			1000
#define ZE03_BUFF_SIZE			10
class TONY_ZE03
{
public:
	TONY_ZE03();
	Stream *ser;
	void 	setSlot(uint8_t slot);
	int16_t read(void);
	uint8_t  checkSum(uint8_t *data,uint8_t len);
	void printHEX(uint8_t *data,size_t len);
	bool waitTout(unsigned long tout );
private:
	uint8_t dataBuf[ZE03_BUFF_SIZE]; 
};

#if !defined(NO_GLOBAL_INSTANCES) && !defined(NO_GLOBAL_SERIAL)
extern TONY_ZE03 TonyZE03;
#endif

#endif
















