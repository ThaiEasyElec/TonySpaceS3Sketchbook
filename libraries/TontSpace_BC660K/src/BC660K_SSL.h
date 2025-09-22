#ifndef BC660K_SSL_h
#define BC660K_SSL_h

#include "Arduino.h"
#include "TontSpace_BC660K.h"
#include "BC660K_SER.h"

#define CA_CERT 		"cacert"
#define CLIENT_CERT 	"clientcert"
#define CLIENT_KEY 		"clientkey"

class BC660K_SSL
{   
	public:
		BC660K_SSL();
		void setContextid(uint8_t id=0);
		void setConnectID(uint8_t id=0);
		bool setSecLevel(uint8_t level);
		
		bool setCert(String cert_type,char *data);

	private:
		uint8_t cont_id = 0;
		uint8_t connect_id = 0;
};

extern BC660K_SSL ssl;



#endif