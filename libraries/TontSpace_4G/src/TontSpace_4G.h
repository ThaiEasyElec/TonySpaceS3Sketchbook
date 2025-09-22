
#ifndef TontSpace_4G_h
#define TontSpace_4G_h

#include "Arduino.h"
#include <Stream.h>
#include "TonyS_S3.h"
#include "TontSpace_4G_def.h"
#include "TontSpace_4G_SER.h"


#define CONTEXT_TYPE_IPV4			1
#define CONTEXT_TYPE_IPV4V6 		2
#define AUTHEN_NONE					0
#define AUTHEN_PAP					1
#define AUTHEN_CHAP					2
#define AUTHEN_PAP_CHAP				3

#define DEFAULT_CONTEXT_ID			1 //1-16
#define DEFAULT_APN 				"INTERNET"
#define DEFAULT_USER 				""
#define DEFAULT_PASSWD 				""

#define DEFAULT_AUTHEN 				AUTHEN_PAP
#define DEFAULT_CONTEXT_TYPE		CONTEXT_TYPE_IPV4

#define DEFAULT_DNS1				"8.8.8.8"
#define DEFAULT_DNS2				"1.1.1.1"

class Tony4G
{   
public:
	Tony4G();
	~Tony4G();
	SER_4G ser;
	void setSlot(uint8_t slot);
	void powerOn(bool onoff);
	void reset();
	bool moduleIsReady(){return modRDY;};
	bool echo(bool onoff);
	bool modRDY;
	bool getSimStatus();
	String getIMSI();
	String getIMEI();
	String getICCID();
	bool getNetworkRegis();
	String cmdCOPS();
	String getOperator();
	String getAccessTech();
	String getNetworkInfo();
	int getSignal();
	bool setAPN(String apn =DEFAULT_APN,String user=DEFAULT_USER,String passwd=DEFAULT_PASSWD,uint8_t contxtID=DEFAULT_CONTEXT_ID,uint8_t contextType=DEFAULT_CONTEXT_TYPE,uint8_t authen=DEFAULT_AUTHEN);
	bool activateNet(uint8_t contxtID=DEFAULT_CONTEXT_ID);
	bool deactivateNet(uint8_t contxtID=DEFAULT_CONTEXT_ID);
	String getIpAddress();
	bool connectInternet(String apn =DEFAULT_APN,String user=DEFAULT_USER,String passwd=DEFAULT_PASSWD);
	bool internetConnected();
	
	bool autoTimeZone(uint8_t mode=1);
	String getTime();
	String setNTP(String server,uint16_t port=123,bool save= true);
	bool setDNS(String addr1=DEFAULT_DNS1,String addr2=DEFAULT_DNS2);
	String ping(String addr);
	
	
private:
	uint8_t powerPin;
	uint8_t _contxtID;
	
};

extern Tony4G LTE;


#endif
















