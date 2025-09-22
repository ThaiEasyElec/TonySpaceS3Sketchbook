#ifndef BC660K_SER_h
#define BC660K_SER_h

#include "Arduino.h"
#include <Stream.h>

#define BC660K_SERIAL_SIZE_RX	1024*2
#define DEFAULT_TOUT 1000
#define SERIAL_TIME_OUT 100

typedef struct SER_RES
{
	int id;
	String data;
	String temp;
}atResp;

class SER_BC660K : public Stream
{
	public:
		SER_BC660K();
		String Rxbuffer;
		~SER_BC660K();
		void initStream(Stream *stream);
		void init(int tx,int rx,unsigned long baud ,uint8_t ch);
		size_t readLTETask();
		bool urcMessageTask();
		atResp waitString(String data,long tout=DEFAULT_TOUT);
		atResp waitString(String data[],uint8_t len,long tout=DEFAULT_TOUT);
		void printHex(uint8_t *data,size_t len);
		String addDoubleQuote(String str);
		bool waitGreaterThanMark(unsigned long tout=DEFAULT_TOUT);
		bool greaterThanMark;
		int signal;
		void (*moduleReady)();
		void (*mqttReceive)(String topic,uint8_t *payload,size_t len);
		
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
		void flushTx()
		{
			if(serch==1)
				Serial1.flush(true);
			if(serch==2)
				Serial2.flush(true);
			
		};
		using Stream::write; // make the other overloads of write visible
	private:
		Stream *ser;
		uint8_t serch;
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