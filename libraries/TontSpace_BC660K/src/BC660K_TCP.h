#ifndef BC660K_TCP_h
#define BC660K_TCP_h

#include "Arduino.h"
#include "TontSpace_BC660K.h"
#include "BC660K_SER.h"

#define SERVICE_TCP				"TCP"
#define SERVICE_UDP				"UDP"
#define SERVICE_TCP_LISTENER	"TCP LISTENER"
#define SERVICE_UDP_SERVICE		"UDP SERVICE"

#define MODE_BUFFER				0
#define MODE_DIRECT				1

#define DATA_FORMAT_TEXT		0
#define DATA_FORMAT_HEX			1

#define VIEW_MODE_COMMA			0
#define VIEW_MODE_NEWLINE		1

#define DISABLE					0
#define ENABLE					1

#define RX_BUFF_SIZE			512
class BC660K_TCP
{   
	public:
		BC660K_TCP();
		void setContextid(uint8_t id=0);
		void setConnectID(uint8_t id=0);
		bool setViewMode(uint8_t mode = VIEW_MODE_COMMA);
		bool setShowLength(uint8_t mode = ENABLE);
		bool setDataFormat(uint8_t send=DATA_FORMAT_TEXT,uint8_t receive=DATA_FORMAT_TEXT);
		bool open(String serviceType,String host,int port,int remotePort=0,uint8_t access_mode=MODE_BUFFER);
		bool close(void);
		bool connected(int8_t connectID = -1);
		bool send(String data);
		bool send(uint8_t *data,size_t len);
		uint8_t TCPrxBuffer[RX_BUFF_SIZE];
		int receive(void);
		uint8_t read(void);
		int readBytes(uint8_t *buff,size_t len); 
	private:
		uint8_t cont_id = 0;
		uint8_t connect_id = 0;
		int RxBuffSize;
		int RxBufftail=-1;
};





#endif