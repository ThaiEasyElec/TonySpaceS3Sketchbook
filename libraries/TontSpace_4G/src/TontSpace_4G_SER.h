#ifndef TontSpace_4G_SER_h
#define TontSpace_4G_SER_h

#include "Arduino.h"
#include <Stream.h>
#include "TonyS_S3.h"

#define LTE_SERIAL_SIZE_RX 1024*10
#define DEFAULT_TOUT 1000
#define SERIAL_TIME_OUT 10
typedef struct SER_RES
{
	int id;
	String data;
	String temp;
}atResp;

class SER_4G : public Stream
{   
public:
	SER_4G();
	~SER_4G();
	String Rxbuffer;
	void setSlot(uint8_t slot,unsigned long baud=115200);
	void initStream(Stream *stream);
	void setSlot(uint8_t slot);
	size_t readLTETask();
	bool urcMessageTask();
	atResp waitString(String data,long tout=DEFAULT_TOUT);
	atResp waitString(String data[],uint8_t len,long tout=DEFAULT_TOUT);
	void printHex(uint8_t *data,size_t len);
	void (*moduleReady)();
	void (*mqttReceive)(String topic,uint8_t *payload,size_t len);
	String addDoubleQuote(String str);
	bool waitGreaterThanMark(unsigned long tout=DEFAULT_TOUT);
	bool greaterThanMark;
//Stream Class 
		virtual int read() { return ser->read();
		};	
		virtual size_t write(uint8_t c){return  ser->write(c);
		};
		virtual int available(){return ser->available();
		};
		virtual int peek(){return ser->peek();
		}; 
		virtual void flush()
		{ser->flush();
		};
		using Stream::write; // make the other overloads of write visible
		
private:
	uint8_t powerPin;
	Stream *ser;
	
};


class stringSplit
{
public:
  stringSplit(String *data,char c_split_);
  int length(){return sizeMaxSplit();}; 
  String at(uint8_t num);
  
private:
  int sizeMaxSplit();
  String *StrData;
  char c_split;
  int numSplit;

};



#endif
