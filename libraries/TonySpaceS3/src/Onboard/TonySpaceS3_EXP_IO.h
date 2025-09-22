
#ifndef TonySpaceS3_EXP_IO_h
#define TonySpaceS3_EXP_IO_h

#include "arduino.h"
#include <Wire.h>
#include "TonySpaceS3_Pins.h"
#include "TonySpaceS3_ARDUINO_IO.h"


#define I2C_EXPIO_ADDR 	0x7A
#define I2C_EXPIO_CLK 	1000000U
#define I2C_MAX_W		124
#define I2C_MAX_R		255

#define MODE_INPUT              0x00
#define MODE_OUTPUT             0x01
#define MODE_INPUT_PULLUP       0x02 
#define MODE_INPUT_PULLDOWN     0x03
#define MODE_INPUT_ANALOG       0x04
#define INPUT_ANALOG            MODE_INPUT_ANALOG
#define MODE_OUTPUT_OPEN_DRAIN  0x05
#define ADC_10BITS				10
#define ADC_12BITS				12

#define MODE_SERIAL_8N1 0x06
#define MODE_SERIAL_8N2 0x0E
#define MODE_SERIAL_7E1 0x24
#define MODE_SERIAL_8E1 0x26
#define MODE_SERIAL_7E2 0x2C
#define MODE_SERIAL_8E2 0x2E
#define MODE_SERIAL_7O1 0x34
#define MODE_SERIAL_8O1 0x36
#define MODE_SERIAL_7O2 0x3C
#define MODE_SERIAL_8O2 0x3E


#define ADDR_NULL_ANS  				0x00
#define ADDR_FW_VER  				0x01
#define ADDR_PINMODE  				0x02
#define ADDR_DIGITAL_W  			0x03
#define ADDR_DIGITAL_R  			0x04
#define ADDR_ANALOG_W  				0x05
#define ADDR_ANALOG_W_FREQ  		0x06
#define ADDR_ANALOG_R  				0x07
#define ADDR_ANALOG_Resolution		0x08

#define ADDR_SERIAL_BEGIN  			0x09
#define ADDR_SERIAL_WRITE  			0x0A
#define ADDR_SERIAL_AVAILABLE  		0x0B
#define ADDR_SERIAL_READ  			0x0C
#define ADDR_SERIAL_PEEK  			0x0D
#define ADDR_SERIAL_FLUSH  			0x0E
#define ADDR_SERIAL_END  			0x0F


class TonySpaceS3_EXP_IO 
{
public:
	TonySpaceS3_EXP_IO();
	bool begin(uint8_t addr=I2C_EXPIO_ADDR);
	bool deviceAvailable(uint8_t addr);
	bool deviceAvailableTout(uint8_t addr,unsigned long tout=200);
	//######################  GPIO Funtion  ######################
	void pinmode(uint8_t pin ,uint8_t type);
	void digitalwrite(uint8_t pin,uint8_t value);
	bool digitalread(uint8_t pin);
	//######################  ANALOG Funtion  ######################
	void analogwrite(uint8_t pin , uint8_t value);
	void analogwritefrequency(uint16_t freq);
	int  analogread(uint8_t pin);
	void analogreadresolution(uint8_t value);
	//######################  SERIAL Funtion  ######################
	void serialBegin(uint8_t ch,unsigned long baud,uint32_t  config =SERIAL_8N1);
	size_t serialWrite(uint8_t ch,uint8_t *dat,size_t len);
	size_t serialAvailable(uint8_t ch);
	size_t serialReadBytes(uint8_t ch,uint8_t *dat,size_t len);
	int serialPeek(uint8_t ch);
	void serialFlush(uint8_t ch);
	void serialEnd(uint8_t ch);
	
private:
	bool writeReg(uint8_t *data,size_t len);
	bool writeReg2(uint8_t *dat1,size_t len1,uint8_t *dat2,size_t len2);
	bool readReg(uint8_t *data,size_t len);
	bool readReg2(uint8_t *dattx,size_t lentx,uint8_t *datrx,size_t lenrx);

	uint8_t Addr_;
};
extern TonySpaceS3_EXP_IO expio;
#endif





















