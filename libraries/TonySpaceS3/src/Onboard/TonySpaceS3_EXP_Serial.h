#ifndef TonySpaceS3_EXP_SERIAL_h
#define TonySpaceS3_EXP_SERIAL_h

#include "arduino.h"
#include "TonySpaceS3_Pins.h"
#include "TonySpaceS3_ARDUINO_IO.h"
#include "TonySpaceS3_EXP_IO.h"
#include "Stream.h"

class TonySpaceS3_EXP_SERIAL  : public Stream
{
	public:
	TonySpaceS3_EXP_SERIAL(uint8_t ch);
	void begin(unsigned long baud, uint32_t config=SERIAL_8N1);	
	void end();
	//Stream Class 
	/*virtual int read(); 
	virtual size_t write(uint8_t c);
	size_t write(uint8_t *c,size_t len);
	virtual int available();
	virtual int peek();
	virtual void flush();
	*/
	int read(); 
	size_t write(uint8_t c);
	size_t write(uint8_t *c,size_t len);
	int available();
	int peek();
	void flush();
	using Stream::write; // make the other overloads of write visible
	size_t readBytes(uint8_t *buffer, size_t length);
	private:
	uint8_t ch_;
	
};






#endif