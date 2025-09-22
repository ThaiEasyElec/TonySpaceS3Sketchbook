#ifndef TontSpace_4G_MQTT_h
#define TontSpace_4G_MQTT_h

#include "Arduino.h"
#include <Stream.h>
#include "TonyS_S3.h"
#include "TontSpace_4G.h"
#include "TontSpace_4G_def.h"
#include "TontSpace_4G_SER.h"


#define DEFAULT_CLIENT_ID 0

class Tony4G_MQTT
{   
public:
	Tony4G_MQTT();
	~Tony4G_MQTT();
	void setClientID(uint8_t id);
	bool setReceiveMode(bool mode = true); // default=BufferMode
	bool connectServer(String addr,uint16_t port);
	bool login(String clientID="",String user="",String passwd="");
	bool connected();
	bool close();
	bool disconnect();
	bool subScribe(String topic,uint8_t qos=1);
	uint8_t available();
	void task();
	bool pub(String topic,uint8_t *payload,size_t len,uint8_t qos=1,uint8_t retain=0);
	bool pub(String topic,String payload,uint8_t qos=1,uint8_t retain=0);


private:
	uint8_t _client_id;
};

extern Tony4G_MQTT LTE_MQTT;



























#endif
