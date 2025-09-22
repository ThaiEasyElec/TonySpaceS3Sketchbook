
#ifndef TonySpace_ZigbeeE180_h
#define TonySpace_ZigbeeE180_h

#include "Arduino.h"
#include <Stream.h>
#include "TonyS_S3.h"
#include "ZigbeeE180Def.h"


#define DATA_FRAME_SIZE 		260
#define DATA_ZB_STAT_SIZE 		39
#define DATA_ZB_CO_STAT_SIZE 	30
#define DEFAULT_TOUT 			100
#define SERIAL_SIZE_RX  		1024*20

//#define BUFFER_PACKET	200
//#define SERIAL_SIZE_RX  DATA_FRAME_SIZE*BUFFER_PACKET

typedef union addr64
{
	uint64_t addr64;
	uint8_t addr[8];
}zbAddr64;
typedef union addr16
{
	uint16_t addr16;
	uint8_t addr[2];
}zbAddr16;
typedef struct addrAll
{
	zbAddr16 shortAddr;
	zbAddr64 longAddr;
}zbAddrAll;
typedef struct NetwotkStatus
{
	uint8_t netStatus; 		//1
	uint8_t devType;   		//1
	uint8_t addr64[8]; 		//8
	uint8_t ch;				//1
	uint8_t panID[2];		//2
	uint8_t addr16[2];		//2
	uint8_t ExpanID[8];		//8
	uint8_t networkKey[16];	//16
}zbStatus;
typedef struct CoordinatorStatus
{
	uint8_t ch;				//1
	uint8_t panID[2];		//2
	uint8_t addr16[2];		//2
	uint8_t ExpanID[8];		//8
	uint8_t networkKey[16];	//16
	uint8_t unknow;			//1
}zbCOStatus;

typedef union CoordinatorStat
{
    zbCOStatus info;
    uint8_t data[DATA_ZB_CO_STAT_SIZE];
}zbCOInfo;

typedef union NetwotkStat
{
    zbStatus info;
    uint8_t data[DATA_ZB_STAT_SIZE];
}zbInfo;
///WaitZDO Resp
#define RESP_SUCCESS 	0x00
#define RESP_FAIL 	    0x01
#define RESP_CNF_FAIL 	0x02

class E180
{   
public:
    E180();
    ~E180();
	Stream *ser;
	void setSlot(uint8_t slot);
	void setSerialCh(uint8_t ch,unsigned long baud=115200);
	void setResetPin(uint8_t pin);
	void HWReset(bool state);
	void setNWkeyPin(uint8_t pin);
	void HWReset();
	void init(Stream *stream);
	//App
	bool getInfo();
	void showInfo();
	String getStringType(uint8_t type);
	bool read_CO_config(void);
	void showCO_Info();
	bool set_CO_ch(uint8_t ch);
	bool set_CO_PANID(uint8_t *panid);
	bool set_CO_ExpanID(uint8_t *addr);
	bool set_CO_NETWORKKEY(uint8_t *nwkey);
	
	bool startNet();
	bool stopNet();
	bool SWreset(uint8_t mode);
	bool reset();
	bool factoryReset();
	bool exitNet();
	bool setDeviceType(uint8_t type);
	unsigned long readBaudrate();
	uint8_t readLowPower();
	bool writeLowPower(uint8_t mode);
	uint8_t transmitPower(uint8_t rw,uint8_t power);
	uint8_t readTransmitPower();
	uint8_t writeTransmitPower(uint8_t dBm);
	
	zbAddr16 getNode16Addr(uint8_t *addr);
	zbAddr64 getNode64Addr(uint8_t *addr);
	zbAddrAll getNodeTable(uint8_t id);
	bool deleteNode(uint8_t *addr64);
	bool sendMsg(uint8_t *addr16,uint8_t direct,uint8_t *data,size_t len);
	
	
	
	//
	void writePacket(uint8_t cmdtype,uint8_t cmdCode,uint8_t *payload=0,uint8_t payload_len=0);
	bool waitCNF(uint8_t type,uint8_t code,uint8_t msgID,unsigned long tout=5000);
	bool waitGetADDR(uint8_t *dataout,uint8_t len,uint8_t type,uint8_t code,uint8_t msgID,unsigned long tout=2000);
	uint8_t waitZDO(uint8_t type,uint8_t code,uint8_t msgID,unsigned long tout=2000);
	bool waitCmdResp(uint8_t type,uint8_t code,unsigned long tout=500);
	bool processFeedbackCmd();
	bool processAsyncPackage();
	void process_CMD_Notify();
	void process_ZCL_IND();
	uint8_t loopReadSerial();
	uint8_t checkSUM(uint8_t *data,uint8_t len);
	bool waitTout(unsigned long tout= DEFAULT_TOUT);
	void printRxFrame();
	void printHex(uint8_t *data,uint8_t len);
	int HexStringToBytes(char *hexStr,uint8_t *output,size_t *outputLen);
	zbAddr64 strAddr64ToByte(String str);
	zbAddr16 strAddr16ToByte(String str);
	bool strNetKeyToByte(String str,uint8_t *out);
	String hexToString(uint8_t *data,uint8_t len);
	uint8_t networkMode;
	zbInfo netInfo;
	zbCOInfo coInfo;
	void (*ZBRxHandler)(uint16_t addr16,int rssi,uint8_t *data,size_t len);
	void (*ZBJoinNWHandler)(zbAddr16 addr16,zbAddr64 addr64,uint8_t type);
	void (*ZBAccessTime)(uint8_t t);
	
private:
	int rst_;
	int nwkey_;
	uint8_t dataFrame[DATA_FRAME_SIZE];
	size_t dataFrameLen;
	
};

extern E180 zb;


#endif
















