#ifndef BC660K_UDP_h
#define BC660K_UDP_h

#include "Arduino.h"
#include "TontSpace_BC660K.h"
#include "BC660K_SER.h"

#define RX_BUFF_SIZE			512

class BC660K_UDP
{   
	public:
		BC660K_UDP();
		void setContextid(uint8_t id=0);
		void setConnectID(uint8_t id=0);
		bool open(String host,int remotePort);
		bool close(void);
		bool connected(int8_t connectID = -1);
		bool send(String data);
		bool send(uint8_t *data,size_t len);
		uint8_t UDPrxBuffer[RX_BUFF_SIZE];
		int receive(void);
		uint8_t read(void);
		int readBytes(uint8_t *buff,size_t len); 
		
		
	private:
		uint8_t cont_id = 0;
		uint8_t connect_id = 0;
		String hostserver;
		int port_;
		int RxBuffSize;
		int RxBufftail=-1;
};

#endif