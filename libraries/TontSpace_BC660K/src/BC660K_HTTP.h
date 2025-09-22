#ifndef BC660K_HTTPS_h
#define BC660K_HTTPS_h

#include "Arduino.h"
#include "TontSpace_BC660K.h"
#include "BC660K_SER.h"
#define DEFAULT_TOUT 80

#define HTTP_READ_FINISH -1
#define HTTP_READ_FAIL	 -2
class BC660K_HTTPS
{   
	public:
		BC660K_HTTPS();
		size_t ContentLength;
		bool setContextid(uint8_t id = 0);
		bool enableSetSSL(uint8_t connectID);
		bool customHeader(bool en);
		bool enableRespHeader(bool EN = false);
		bool setURL(String url,uint16_t tout=DEFAULT_TOUT);
		uint16_t get(uint16_t tout=DEFAULT_TOUT);
		uint16_t post(String data,uint16_t tout=DEFAULT_TOUT);

		int readData(uint8_t *buffer,size_t sizeBuf);
		bool readFinish = false;
	private:
		uint8_t cont_id = 0;
};





#endif