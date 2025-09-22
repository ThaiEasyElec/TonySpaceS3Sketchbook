#ifndef _BC660K_MQTT_h
#define _BC660K_MQTT_h

#include "Arduino.h"
#include "TontSpace_BC660K.h"
#include "BC660K_SER.h"

#define DEFAULT_TCP_CONNEC_ID 		0
#define DEFAULT_KEEPALIVE			120 //SEC
#define DEFAULT_PKT_TIMEOUT			3 	//SEC
#define DEFAULT_RETRY_TIMES			3 	//Times
class BC660K_MQTT
{   
	public:
		BC660K_MQTT();
		~BC660K_MQTT();
		
		void defaultInit();
		bool enableShowRecvlen(bool en=true);
		bool keepAlive(int timeSEC=DEFAULT_KEEPALIVE);
		bool setTimeOut(uint8_t pkt_timeout=DEFAULT_PKT_TIMEOUT,uint8_t retry_times=DEFAULT_RETRY_TIMES);
		
		void setTCPConnectID(uint8_t id){_client_id = id;};
		bool connectServer(String addr,uint16_t port);
		bool close();
		bool login(String clientID,String user,String passwd);
		bool connected();
		bool disconnect();
		bool subScribe(String topic,uint8_t qos=1);
		bool pub(String topic,uint8_t *payload,size_t len,uint8_t qos=1,uint8_t retain=0);
		bool pub(String topic,String payload,uint8_t qos=1,uint8_t retain=0);
		unsigned long getTimeOUT();
	private:
		uint8_t _client_id;
		uint16_t msgID;
		uint8_t _pkt_timeout;
		uint8_t _retry_times;
	
};

extern BC660K_MQTT NBIOT_MQTT;



#endif