#ifndef BC660K_h
#define BC660K_h

#include "Arduino.h"
#include <Stream.h>
#include "TonyS_S3.h"
#include "BC660K_SER.h"

#define POWER_ON 		HIGH
#define POWER_OFF 		LOW

#define SLEEP_DISABLE	0
#define SLEEP_ENABLE	1
#define SLEEP_LIGHT		2

#define DEFAULT_CONTEXT_ID		0
#define DEFAULT_DNS1			"8.8.8.8"
#define DEFAULT_DNS2			"1.1.1.1"
class BC660K
{ 
  public:
	bool modRDY;
	SER_BC660K ser;
	BC660K();
	~BC660K();
	void setSlot(uint8_t slot);
	void init(int tx,int rx,int powerPin,uint8_t serCH=1,unsigned long Baud=115200);
	void setContextID(uint8_t id){_contxtID=id;};
	void power(uint8_t onoff);
	void reset();
	bool moduleIsReady();//{return modRDY;};
	bool echo(bool onoff);
	bool sleepMode(uint8_t mode); // 0disable, 1 Enable, 2 Enable light sleep only, wakeup by the Main UART or PSM_EINT
	bool setDNS(String addr1=DEFAULT_DNS1,String addr2=DEFAULT_DNS2);
	bool getSimStatus();
	String getIMSI();
	String getIMEI();
	String getICCID();
	bool getNetworkRegis();
	bool LEDMode(bool onoff);
	String cmdCOPS();
	String getOperator();
	int getSignal();
	uint8_t getSignalPercen();
	bool PSAttach(bool onoff);
	String getIpAddress();
	String ping(String addr);
	String setNTP(String server,uint16_t port=123,bool save= true);
	String getTime();
	
 private:
	int powerPin_;
	uint8_t _contxtID;
};

extern BC660K NBIOT;
#endif 