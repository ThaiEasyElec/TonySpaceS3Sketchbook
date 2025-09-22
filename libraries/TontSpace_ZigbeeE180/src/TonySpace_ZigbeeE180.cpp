
#include "TonySpace_ZigbeeE180.h"
#include "TontSpace_4G.h"

E180 zb;
void RxHandler_(uint16_t addr16,int rssi,uint8_t *data,size_t len)
{
	
}
void JoinNWHandler_(zbAddr16 addr16,zbAddr64 addr64,uint8_t type){}
void AccessTime_(uint8_t t){}

E180::E180()
{
	rst_=-1;
	nwkey_=-1;
	networkMode = ZB_NULL;
	memset(netInfo.data,0xFF,DATA_ZB_STAT_SIZE);
	memset(coInfo.data,0xFF,DATA_ZB_CO_STAT_SIZE);
	ZBRxHandler = RxHandler_;
	ZBJoinNWHandler = JoinNWHandler_;
	ZBAccessTime = AccessTime_;
}
E180::~E180()
{
}
void E180::setSlot(uint8_t slot)
{
	uint8_t rst_pin = 0;
	uint8_t nwkey_pin = 0;
	uint8_t ser_ch;
	switch(slot)
	{
		case  SLOT1 :
			ser_ch = 1;
			rst_pin = IO10;
			nwkey_pin = IO0;
		break;
		case  SLOT1_U :
			ser_ch = 1;
			rst_pin = IO11;
			nwkey_pin = IO1;
		break;
		case  SLOT2 :
			ser_ch = 1;
			rst_pin = IO8;
			nwkey_pin = IO2;
		break;
		case  SLOT2_U :
			ser_ch = 1;
			rst_pin = IO9;
			nwkey_pin = IO3;
		break;
		case  SLOT3 :
			ser_ch = 1;
			rst_pin = IO6;
			nwkey_pin = IO4;
		break;
		case  SLOT3_U :
			ser_ch = 1;
			rst_pin = IO7;
			nwkey_pin = IO5;
		break;
		case  SLOT4 :
			ser_ch = 2;
			rst_pin = IO4;
			nwkey_pin = IO6;
		break;
		case  SLOT4_U :
			ser_ch = 2;
			rst_pin = IO5;
			nwkey_pin = IO7;
		break;
		case  SLOT5 :
			ser_ch = 2;
			rst_pin = IO2;
			nwkey_pin = IO8;
		break;
		case  SLOT5_U :
			ser_ch = 2;
			rst_pin = IO3;
			nwkey_pin = IO9;
		break;
		case  SLOT6 :
			ser_ch = 2;
			rst_pin = IO0;
			nwkey_pin = IO10;
		break;
		case  SLOT6_U :
			ser_ch = 2;
			rst_pin = IO1;
			nwkey_pin = IO11;
		break;
	}
	setSerialCh(ser_ch);
	setResetPin(rst_pin);
	setNWkeyPin(nwkey_pin);

}
void E180::setSerialCh(uint8_t ch,unsigned long baud)
{
	if(ch==1)
	{
		Serial1.begin(baud,SERIAL_8N1,RX1,TX1);
		Serial1.setRxBufferSize(SERIAL_SIZE_RX);
		init(&Serial1);
	}	
	if(ch==2)
	{
		Serial2.begin(baud,SERIAL_8N1,RX2,TX2);
		Serial2.setRxBufferSize(SERIAL_SIZE_RX);
		init(&Serial2);
	}	
}
void E180::setResetPin(uint8_t pin)
{
	rst_ = pin;
	Tony.pinMode(rst_, OUTPUT);
	Tony.digitalWrite(rst_,LOW);
}
void E180::setNWkeyPin(uint8_t pin)
{
	nwkey_=pin;
	Tony.pinMode(nwkey_, OUTPUT);
	Tony.digitalWrite(nwkey_,LOW);
}
void E180::HWReset()
{
	if(rst_==-1)
		return;
	HWReset(LOW);
	delay(100);
	HWReset(HIGH);
	delay(100);
	HWReset(LOW);
}
void E180::HWReset(bool state)
{
	if(rst_==-1)
		return;
	Tony.digitalWrite(rst_,state);
}
void E180::init(Stream *stream)
{
	ser = stream;
}
bool E180::getInfo()
{
	memset(netInfo.data,0xFF,DATA_ZB_STAT_SIZE);
	writePacket(TYPE_CFG,CFG_STATUS);
	if(waitCmdResp(TYPE_CFG,CFG_STATUS))
	{
		memcpy(netInfo.data,dataFrame+ADDR_DATA,dataFrame[ADDR_LEN]-3);
		return true;
	}
	return false;
}
void E180::showInfo()
{
	Serial.println(F("<<<--Network Status-->>>"));
	Serial.print(F("NetStatus: "));
	Serial.println(netInfo.info.netStatus==NETWORK_OK?"OK":"Fail");
	
	Serial.print(F("Device Type: "));
	Serial.println(getStringType(netInfo.info.devType));
	/*switch(netInfo.info.devType)
	{	
		case DEV_TYPE_CORODINATOR:
			Serial.println(F("Coordinator"));
		break;
		case DEV_TYPE_ROUTER:
			Serial.println(F("Router"));
		break;
		case DEV_TYPE_ENDDEVICE:
			Serial.println(F("End Node"));
		break;
		default:
			Serial.println(F("Unknow"));
		break;
	}
	*/
	Serial.print(F("MAC address: "));
	printHex(netInfo.info.addr64,8);
	Serial.print(F("Channel: "));
	Serial.println(netInfo.info.ch);
	Serial.print(F("PAN ID: "));
	printHex(netInfo.info.panID,2);
	Serial.print(F("Short Address: "));
	printHex(netInfo.info.addr16,2);
	Serial.print(F("Extended PANID: "));
	printHex(netInfo.info.ExpanID,8);
	Serial.print(F("Network key: "));
	printHex(netInfo.info.networkKey,16);
	
	Serial.println(F("<<<------------>>>"));
}
String E180::getStringType(uint8_t type)
{
	String type_str;
	switch(type)
	{	
		case DEV_TYPE_CORODINATOR:
			type_str = "Coordinator";
		break;
		case DEV_TYPE_ROUTER:
			type_str = "Router";
		break;
		case DEV_TYPE_ENDDEVICE:
			type_str = "End Node";
		break;
		default:
			type_str = "Unknow";
		break;
   }
	return type_str;
}
bool E180::read_CO_config(void)
{
	uint8_t data[1]={CFG_CO_READ};
	writePacket(TYPE_CFG,CFG_CO_CONFIG,data,1);
	
	if(waitCmdResp(TYPE_CFG,CFG_CO_CONFIG))
	{
		//printRxFrame();
		if(dataFrame[ADDR_DATA]==0)
		{
			memset(coInfo.data,0xFF,DATA_ZB_CO_STAT_SIZE);
			memcpy(coInfo.data,dataFrame+ADDR_DATA+1,DATA_ZB_CO_STAT_SIZE);
			return true;
		}
	}
	return false;
}
void E180::showCO_Info()
{
	Serial.println(F("<<<--Coordinator Status-->>>"));
	
	Serial.print(F("Channel: "));
	Serial.println(coInfo.info.ch);
	Serial.print(F("PAN ID: "));
	printHex(coInfo.info.panID,2);
	Serial.print(F("Short Address: "));
	printHex(coInfo.info.addr16,2);
	Serial.print(F("Extended PANID: "));
	printHex(coInfo.info.ExpanID,8);
	Serial.print(F("Network key: "));
	printHex(coInfo.info.networkKey,16);
	
	Serial.println(F("<<<------------>>>"));
}

bool E180::set_CO_ch(uint8_t ch)
{
	if(read_CO_config())
	{
		if((ch>=11)&&(ch<=26))
			coInfo.info.ch = ch;
		else
		{
			randomSeed(analogRead(0));
			coInfo.info.ch = random(11, 26);;
		}
		uint8_t s =DATA_ZB_CO_STAT_SIZE+1;
		uint8_t data[s]={0x01};
		memcpy(data+1,coInfo.data,DATA_ZB_CO_STAT_SIZE);
		writePacket(TYPE_CFG,CFG_CO_CONFIG,data,s);
		if(waitCmdResp(TYPE_CFG,CFG_CO_CONFIG))
		{
			//printRxFrame();
			if(dataFrame[ADDR_DATA]==0)
				return true;
		}
	}
	return false;
}
bool E180::set_CO_PANID(uint8_t *panid)
{
	if(read_CO_config())
	{
		
		memcpy(coInfo.info.panID,panid,2);
		uint8_t s =DATA_ZB_CO_STAT_SIZE+1;
		uint8_t data[s]={0x01};
		memcpy(data+1,coInfo.data,DATA_ZB_CO_STAT_SIZE);
		writePacket(TYPE_CFG,CFG_CO_CONFIG,data,s);
		if(waitCmdResp(TYPE_CFG,CFG_CO_CONFIG))
		{
			//printRxFrame();
			if(dataFrame[ADDR_DATA]==0)
				return true;
		}
	}
	return false;
}

bool E180::set_CO_ExpanID(uint8_t *addr)
{
	if(read_CO_config())
	{
		memcpy(coInfo.info.ExpanID,addr,8);
		/*coInfo.info.ch = 22;
		coInfo.info.panID[0]=0xAA;
		coInfo.info.panID[1]=0x11;
		coInfo.info.networkKey[0]=0x01;
		*/
		uint8_t s =DATA_ZB_CO_STAT_SIZE+1;
		uint8_t data[s]={0x01};
		memcpy(data+1,coInfo.data,DATA_ZB_CO_STAT_SIZE);
		writePacket(TYPE_CFG,CFG_CO_CONFIG,data,s);
		if(waitCmdResp(TYPE_CFG,CFG_CO_CONFIG))
		{
			//printRxFrame();
			if(dataFrame[ADDR_DATA]==0)
				return true;
		}
	}
	return false;
}
bool E180::set_CO_NETWORKKEY(uint8_t *nwkey)
{
	if(read_CO_config())
	{
		memcpy(coInfo.info.networkKey,nwkey,16);
		uint8_t s =DATA_ZB_CO_STAT_SIZE+1;
		uint8_t data[s]={0x01};
		memcpy(data+1,coInfo.data,DATA_ZB_CO_STAT_SIZE);
		writePacket(TYPE_CFG,CFG_CO_CONFIG,data,s);
		if(waitCmdResp(TYPE_CFG,CFG_CO_CONFIG))
		{
			//printRxFrame();
			if(dataFrame[ADDR_DATA]==0)
				return true;
		}
	}
	return false;
}
bool E180::startNet()
{
	writePacket(TYPE_CFG,CFG_START_NETWORK);
	if(waitCmdResp(TYPE_CFG,CFG_START_NETWORK))
	{
		if(dataFrame[ADDR_DATA]==0)
			return true;
	}
	return false;
}
bool E180::stopNet()
{
	writePacket(TYPE_CFG,CFG_STOP_NETWORK);
	if(waitCmdResp(TYPE_CFG,CFG_STOP_NETWORK))
	{
		if(dataFrame[ADDR_DATA]==0)
			return true;
	}
	return false;
}
bool E180::SWreset(uint8_t mode)
{
	uint8_t panid[2]={0xFF,0xFF};
	uint8_t ch = 0;
	if(mode != MOD_RESET)
	{
		panid[0] = netInfo.info.panID[0];
		panid[1] = netInfo.info.panID[1];
		ch = netInfo.info.ch;
	}
	uint8_t data[4]={mode,panid[0],panid[1],ch};
	writePacket(TYPE_CFG,CFG_RESET,data,4);
	if(waitCmdResp(TYPE_CFG,CFG_RESET))
	{
		if(dataFrame[ADDR_DATA]==0)
			return true;
	}
	return false;
}
bool E180::reset()
{
	return SWreset(MOD_RESET);
}
bool E180::factoryReset()
{
	return SWreset(MOD_FACTORY_RESET);
}
bool E180::exitNet()
{
	return SWreset(MOD_OFF_NET);
}
bool E180::setDeviceType(uint8_t type)
{
	uint8_t data[1]={type};
	writePacket(TYPE_CFG,CFG_NODE_TYPE,data,1);
	if(waitCmdResp(TYPE_CFG,CFG_NODE_TYPE))
	{
		if(dataFrame[ADDR_DATA]==0)
			return true;
	}
	return false;
}
unsigned long E180::readBaudrate()
{
	uint8_t data[3]={0x00,0x00,0x00}; //portModule =0 ,0x0000 Baudrate
	writePacket(TYPE_CFG,CFG_READ_LOCAL_PROPETIES,data,3);
	
	if(waitCmdResp(TYPE_CFG,CFG_READ_LOCAL_PROPETIES))
	{
		if(dataFrame[ADDR_DATA]==0)
		{
			unsigned long baud=0;
			baud |= dataFrame[ADDR_DATA+4]<<24;
			baud |= dataFrame[ADDR_DATA+3]<<16;
			baud |= dataFrame[ADDR_DATA+2]<<8;
			baud |= dataFrame[ADDR_DATA+1];
			return baud;
		}	
	}
	return 0;
}
uint8_t E180::readLowPower()
{
	uint8_t data[3]={0x00,0x04,0x00}; //portModule =0 ,0x0004 LP Level
	writePacket(TYPE_CFG,CFG_READ_LOCAL_PROPETIES,data,3);
	if(waitCmdResp(TYPE_CFG,CFG_READ_LOCAL_PROPETIES))
	{
		if(dataFrame[ADDR_DATA]==0)
		{
			return(dataFrame[ADDR_DATA+1]);
		}
	}
	return 0xFF;
}
bool E180::writeLowPower(uint8_t mode)
{
	uint8_t data[4]={0x00,0x04,0x00,mode}; //portModule =0 ,0x0004 LP Level
	writePacket(TYPE_CFG,CFG_WRITE_LOCAL_PROPETIES,data,4);
	if(waitCmdResp(TYPE_CFG,CFG_WRITE_LOCAL_PROPETIES))
	{
		if(dataFrame[ADDR_DATA]==0)
		{
			return true;
		}
	}
	return false;
}
uint8_t E180::transmitPower(uint8_t rw,uint8_t power)
{
	uint8_t data[2]={rw,power};
	writePacket(TYPE_CFG,CFG_RW_TRANSMIT_POWER,data,2);
	if(waitCmdResp(TYPE_CFG,CFG_RW_TRANSMIT_POWER))
	{
		if(dataFrame[ADDR_DATA]==0)
		{
			if(rw==TRANS_WRITE)
				return power;
			return(dataFrame[ADDR_DATA+1]);
		}
	}
	return 0xFF;
}
uint8_t E180::readTransmitPower()
{
	return transmitPower(TRANS_READ,0);
}
uint8_t E180::writeTransmitPower(uint8_t dBm)
{
	return transmitPower(TRANS_WRITE,dBm);
}
zbAddr16 E180::getNode16Addr(uint8_t *addr)
{
	zbAddr16 addrret;
	addrret.addr16 =0xFFFF;
	uint8_t data[10]={0xFD,0xFF};
	
	memcpy(data+2,addr,8);
	writePacket(TYPE_ZDO_REQ,GET_NODE_16_ADDR,data,10);
	if(waitCmdResp(TYPE_ZDO_REQ,GET_NODE_16_ADDR,5000))
	{
		//printRxFrame();
		if(dataFrame[ADDR_DATA]==0)
		{
			uint8_t resindex = dataFrame[ADDR_DATA+1];
			uint8_t addr[2];
			uint8_t len;
			bool ret = waitGetADDR(addrret.addr,len,TYPE_ZDO_RSP,GET_NODE_16_ADDR,resindex);
		}	
	}
	return addrret;
}
zbAddr64 E180::getNode64Addr(uint8_t *addr)
{
	zbAddr64 addrret;
	addrret.addr64 = 0;
	uint8_t data[2];
	memcpy(data,addr,2);
	writePacket(TYPE_ZDO_REQ,GET_NODE_64_ADDR,data,2);
	if(waitCmdResp(TYPE_ZDO_REQ,GET_NODE_64_ADDR))
	{
		if(dataFrame[ADDR_DATA]==0)
		{
			uint8_t resindex = dataFrame[ADDR_DATA+1];
			uint8_t len;
			waitGetADDR(addrret.addr,len,TYPE_ZDO_RSP,GET_NODE_64_ADDR,resindex);
			//printHex(addrret.addr,8);
		}
	}
	return addrret;
}
bool E180::deleteNode(uint8_t *addr64)
{
	zbAddr16 shortAddr = getNode16Addr(addr64);
	if(shortAddr.addr16==0xFFFF)
	{
		Serial.println("Node not found");
		return false;
	}
	uint8_t data[12];
	memset(data,0,12);
	memcpy(data,shortAddr.addr,2);
	memcpy(data+2,addr64,8);	
	writePacket(TYPE_ZDO_REQ,0x34,data,12);
	if(waitCmdResp(TYPE_ZDO_REQ,0x34))
	{
		if(dataFrame[ADDR_DATA]==0)
		{
			uint8_t resindex = dataFrame[ADDR_DATA+1];	
			uint8_t len;
			uint8_t addr_[2];
			if(waitGetADDR(addr_,len,TYPE_ZDO_RSP,0x34,resindex))
			{
				return true;
			}
		}
	}
	return false;
}
bool E180::sendMsg(uint8_t *addr16,uint8_t direct,uint8_t *data,size_t len)
{
	static uint8_t frameID=0;
	size_t data_len = len+12;
	uint8_t data_tx[data_len];
	data_tx[0] = 0x00; 	//out Port
	data_tx[1] = addr16[0]; //address 16 lsb
	data_tx[2] = addr16[1]; //address 16 msb
	data_tx[3] = 0x01;//0x01; 	//Destination port
	data_tx[4] = frameID++;//frameID++;		//Frame number
	data_tx[5] = DIR_C2S;//direct;	//C2S =0 ,S2C =1
	data_tx[6] = 0x08;		//Cluster ID 0xFC08 LSB
	data_tx[7] = 0xFC;		//Cluster ID 0xFC08 MSB
	data_tx[8] = 0x00;		//Manufacturer code: 0x2000 LSB
	data_tx[9] = 0x20;		//Manufacturer code: 0x2000 MSB
	data_tx[10]= 0x00;		//Resp Mode
	data_tx[11]= 0x00;		//Command ID Transparent transmission
	memcpy(data_tx+12,data,len);
	writePacket(NETWORK_CONF,ZCL_SEND_CMD,data_tx,data_len);
	if(waitCmdResp(NETWORK_CONF,ZCL_SEND_CMD,5000))
	{
		//printRxFrame();
		if(dataFrame[ADDR_DATA]==0)
		{
			uint8_t resindex = dataFrame[ADDR_DATA+1];
			if(waitCNF(TYPE_SEND_CNF,0x02,data_tx[4]))
			{
				//Serial.println("RX Frame ZCL");
				//printRxFrame();
				Serial.println("Send OK");
				return true;
			}
		}
	}
	Serial.println("Send Fail!!!");
	return false;
}

zbAddrAll E180::getNodeTable(uint8_t id)
{
	zbAddrAll addr;
	addr.shortAddr.addr16 = 0xFFFF;
	addr.longAddr.addr64 = 0xFFFFFFFFFFFFFFFF;
	uint8_t data[3]={id,0x00,0x01};
	writePacket(CFG_STATUS,CFG_READ_ADDRESS_TABLE,data,3);
	if(waitCmdResp(CFG_STATUS,CFG_READ_ADDRESS_TABLE))
	{
		if(dataFrame[ADDR_DATA]==0)
		{
			memcpy(addr.shortAddr.addr,dataFrame+7,2);
			memcpy(addr.longAddr.addr,dataFrame+9,8);	
		}
	}
	return addr;
}






/*
#define RESP_SUCCESS 	0x00
#define RESP_FAIL 	    0x01
#define RESP_CNF_FAIL 	0x02
*/

bool E180::waitCNF(uint8_t type,uint8_t code,uint8_t msgID,unsigned long tout)
{
	unsigned long pvwait = millis();
	do
	{
		//0x55 0x0A 0x8F 0x02 0x00 0xFC 0x56 0x01 0x29 0x00 0x00 0x0F 
		if(loopReadSerial()==2)
		{
			uint8_t f_type = dataFrame[ADDR_TYPE_CMD];
			uint8_t cmd_code = dataFrame[ADDR_CMD_CODE];
			uint8_t id = dataFrame[8];
			if((f_type==type)&&(cmd_code==code)&&(id==msgID))
			{
				if(dataFrame[10]==0)
					return true;
				else if(dataFrame[10]==0x03)
					Serial.println(F("ZCL_ERR: lookup table not foud"));
				else if(dataFrame[10]==0x18)
					Serial.println(F("ZCL_ERR: Not enough cache"));
				else if(dataFrame[10]==0x66)
					Serial.println(F("ZCL_ERR: Failed to send data"));
				return false;	
			}
		}
	}
	while((millis()-pvwait)<tout);
	Serial.print("TimeOut : ");
	Serial.print(type,HEX);
	Serial.print(" ");
	Serial.print(code,HEX);
	Serial.print(" ");
	Serial.print(msgID,HEX);
	Serial.println();
	return false;
}
bool E180::waitGetADDR(uint8_t *dataout,uint8_t len,uint8_t type,uint8_t code,uint8_t msgID,unsigned long tout)
{
	unsigned long pvwait = millis();
	uint8_t flagsuccess=false;
	do
	{
		if(loopReadSerial()==2)
		{
			uint8_t f_type = dataFrame[ADDR_TYPE_CMD];
			uint8_t cmd_code = dataFrame[ADDR_CMD_CODE];
			uint8_t id = dataFrame[6];
			if((f_type==type)&&(cmd_code==code)&&(id==msgID))
			{
				
				if(code == GET_NODE_16_ADDR)
				{
					memcpy(dataout,dataFrame+4,2);
					len = 2;
				}
				if(code == GET_NODE_64_ADDR)
				{
					memcpy(dataout,dataFrame+8,8);
					len = 8;
				}
				flagsuccess = true;
			}
			if((f_type==TYPE_SEND_CNF)&&(cmd_code==CNF_GET_ADDR)&&(id==msgID))
			{
				if(flagsuccess)
				{
					
					uint8_t res =  dataFrame[7];
					if(res!=0)
					{
						return false;
					}
					else
						return true;
				}
			}
		}
	}
	while((millis()-pvwait)<tout);
	Serial.print("TimeOut : ");
	Serial.print(type,HEX);
	Serial.print(" ");
	Serial.print(code,HEX);
	Serial.print(" ");
	Serial.print(msgID,HEX);
	Serial.println();
	return false;
}
uint8_t E180::waitZDO(uint8_t type,uint8_t code,uint8_t msgID,unsigned long tout)
{
	uint8_t resp=RESP_FAIL;
	unsigned long pvwait = millis();
	do
	{
		if(loopReadSerial()==2)
		{
			uint8_t f_type = dataFrame[ADDR_TYPE_CMD];
			uint8_t cmd_code = dataFrame[ADDR_CMD_CODE];
			uint8_t id = dataFrame[6];
			if((f_type==type)&&(cmd_code==code)&&(id==msgID))
			{
				resp = RESP_SUCCESS;
				return resp;
			}
			if((f_type==TYPE_SEND_CNF)&&(cmd_code==code)&&(id==msgID))
			{
				uint8_t res =  dataFrame[7];
				if(res!=0)
					resp = RESP_CNF_FAIL;
				else
					return resp;
			}
		}
	}
	while((millis()-pvwait)<tout);
	Serial.print("TimeOut : ");
	Serial.print(type,HEX);
	Serial.print(" ");
	Serial.print(code,HEX);
	Serial.print(" ");
	Serial.print(msgID,HEX);
	Serial.println();
	return resp;
}
bool E180::waitCmdResp(uint8_t type,uint8_t code,unsigned long tout)
{
	unsigned long pvwait = millis();
	do
	{
		if(loopReadSerial()==2)
		{
			if((dataFrame[ADDR_TYPE_CMD]==type)&&(dataFrame[ADDR_CMD_CODE]==code))
				return true;
			else
				printRxFrame();
		}
	}
	while((millis()-pvwait)<tout);
	Serial.print("TimeOut : ");
	Serial.print(type,HEX);
	Serial.print(" ");
	Serial.print(code,HEX);
	Serial.println();
	return false;
}
void E180::writePacket(uint8_t cmdtype,uint8_t cmdCode,uint8_t *payload,uint8_t payload_len)
{
	size_t alllen = payload_len+5;
	size_t framelen = payload_len+3;
	uint8_t data[alllen]={FRAME_HEAD,framelen,cmdtype,cmdCode};
	memcpy(data+4,payload,payload_len);
	uint8_t chksum = checkSUM(data+2,framelen-1);
	data[alllen-1] = chksum;
	ser->write(data,alllen);
}
uint8_t E180::loopReadSerial()
{
	static uint8_t loopcnt=0;
	
	if(loopcnt>=5)
	{
		//Serial.println("\r\n\r\nExit Loop\r\n\r\n");
		loopcnt=0;
		LTE.ser.readLTETask();
		//return 0 ;
	}
			
	while(ser->available())
	//if(ser->available())
	{
		uint8_t c = ser->read();
		if(c == FRAME_HEAD)
		{
			loopcnt++;
			
			if(waitTout())
			{
				uint8_t len = ser->read();	
				uint8_t buf[len+2]={c,len};
				
				if(len > ser->available())
				{
					Serial.println("\r\nWait RX \r\n");
					waitTout();
				}
				if(len > ser->available())
				{
					Serial.println("\r\nRx size Error!!");
					return 0;
				}
				uint8_t rlen = ser->readBytes(buf+2,len);
				
				uint8_t chk = checkSUM(buf+2,len-1);
				if(chk == buf[len+1])
				{
					//Serial.println("Data OK");
					dataFrameLen=0;
					memset(dataFrame,0,DATA_FRAME_SIZE);
					memcpy(dataFrame,buf,len+2);
					dataFrameLen = len+2;
					if(!processAsyncPackage())
					{
						//processFeedbackCmd();
						return 2;
					}
					else
						return 1;
				}
				else
					Serial.println("Data Fail");
			}
			/*if(loopcnt>=5)
			{
				Serial.println("Exit Loop");
				return 0 ;
			}
			*/
		
		}
		
	
	}
	return 0;
}
bool E180::processFeedbackCmd()
{
	
	return false;
}
bool E180::processAsyncPackage()
{
	bool ret=false;
	uint8_t cmd_type = dataFrame[ADDR_TYPE_CMD];
	switch(cmd_type)
	{
		case TYPE_NOTIFY:
			//Serial.println("TYPE_NOTIFY");
			process_CMD_Notify();
			ret=true;
		break;
		case TYPE_ZDO_RSP:
			Serial.println("TYPE_ZDO_RSP");
			//printRxFrame();
			ret=false;
		break;
		case TYPE_ZCL_IND:
			//Serial.println("TYPE_ZCL_IND");
			process_ZCL_IND();
			//printRxFrame();
			ret=true;
		break;
		case TYPE_SEND_CNF:
			//Serial.println("TYPE_SEND_CNF");
			//printRxFrame();
			ret=false;
		break;
		case TYPE_CMD_ERROR:
			Serial.println("TYPE_CMD_ERROR");
			ret=true;
		break;
	}
	return ret;
}
void E180::process_CMD_Notify()
{
	String nodeTypestr[4]={"Coordinator","Router","No Sleep END","Sleep END"};
	uint8_t cmd_code = dataFrame[ADDR_CMD_CODE];
	//static uint8_t last_join_Type=0;
	switch(cmd_code)
	{
		case DEV_STARTUP:
			Serial.println(F("Device startup"));
			Serial.print(F("Firmware Ver: "));
			Serial.print(dataFrame[ADDR_CMD_CODE+2],HEX);
			Serial.println();
		break;
		case NETWORK_CHANGE:
			Serial.print(F("NetWork Status Change: "));
			static String netstat[3]={"Not NETWORK","NETWORKED","NETWORK Config"};
			networkMode = dataFrame[ADDR_CMD_CODE+1];
			Serial.println(netstat[networkMode]);
		break;
		case NETWORK_ACCESS_TIME:
			/*Serial.print("Allow network access time: ");
			Serial.print(dataFrame[ADDR_DATA]);
			Serial.println(" sec");
			*/
			(*ZBAccessTime)(dataFrame[ADDR_DATA]);
		break;
		case DETECT_NODE_ACCESS:
			Serial.println("Detect node access to the network");
			Serial.print("Addr64: ");printHex(dataFrame+ADDR_DATA,8);
			Serial.print("Addr16: ");printHex(dataFrame+ADDR_DATA+8,2);
			Serial.print("Parent: ");printHex(dataFrame+ADDR_DATA+8+2,2);
			Serial.print("Type: ");printHex(dataFrame+ADDR_DATA+8+2+2,1);
			//last_join_Type = dataFrame[ADDR_DATA+8+2+2];
		break;
		case SHORT_ADDR_NOTIF:
			/*Serial.println("Node short address notification");
			Serial.print("Addr64: ");printHex(dataFrame+ADDR_DATA,8);
			Serial.print("Addr16: ");printHex(dataFrame+ADDR_DATA+8,2);
			Serial.print("Node Type: ");Serial.println(nodeTypestr[dataFrame[14]]);
			*/
			zbAddr64 addr64;
			zbAddr16 addr16;
			
			memcpy(addr64.addr,dataFrame+ADDR_DATA,8);
			memcpy(addr16.addr,dataFrame+ADDR_DATA+8,2);
			(*ZBJoinNWHandler)(addr16,addr64,dataFrame[14]);
		break;
		case DEV_INFO_NOTIF:
			//Serial.println("Device information notification");
		break;
		case DEV_EXIT_NETWORK:
			Serial.println("Device disconnected from the network");
			Serial.print("Addr64: ");printHex(dataFrame+ADDR_DATA,8);	
		break;
		case SYS_DEBUG_MSG:
			//Serial.println("E180 Sys Debug MSG");
		break;
		default:
			printRxFrame();
		break;
		
	}
}
void  E180::process_ZCL_IND()
{
	uint8_t cmd_code = dataFrame[ADDR_CMD_CODE];
	if(cmd_code == 0x0F)
	{
		/*printRxFrame();
		Serial.print("Address: ");printHex(dataFrame+5,2);
		int rssi = dataFrame[14]-256;
		Serial.print("RSSI: ");Serial.println(rssi);
		Serial.write(dataFrame+16,dataFrameLen-17);
		Serial.println();
		*/
		
		zbAddr16 addr; 
		memcpy(addr.addr,dataFrame+5,2);
		int rssi = dataFrame[14]-256;
		(*ZBRxHandler)(addr.addr16,rssi,dataFrame+16,dataFrameLen-17);
	}
	
}







// Utility code
uint8_t E180::checkSUM(uint8_t *data,uint8_t len)
{
	uint8_t sum = 0;
	for(uint8_t i=0;i<len;i++)
	{
		sum ^= data[i];
	}
	return sum;
}

bool E180::waitTout(unsigned long tout )
{
	unsigned long pv_waitTout = millis();
	do{
		if(ser->available()>0)
			return true;
	}
	while((millis()-pv_waitTout)<tout);
	return false;
}
void E180::printRxFrame()
{
	printHex(dataFrame,dataFrameLen);	
}
void E180::printHex(uint8_t *data,uint8_t len)
{
	//Serial.println("SHOW Hex");
	//Serial.println();
	for(uint8_t i=0;i<len;i++)
	{
		Serial.print("0x");
		if(data[i]<16)
			Serial.print("0");
		Serial.print(data[i],16);
		Serial.print(" ");
	}
	Serial.println();
}
zbAddr64 E180::strAddr64ToByte(String str)
{
	zbAddr64 addr;
	size_t len;
	str.toUpperCase();
	int ret = HexStringToBytes((char*)str.c_str(),addr.addr,&len);
	if(ret!=0)
		addr.addr64=0;
	return addr;
}
zbAddr16 E180::strAddr16ToByte(String str)
{
	zbAddr16 addr;
	size_t len;
	str.toUpperCase();
	int ret = HexStringToBytes((char*)str.c_str(),addr.addr,&len);
	if(ret!=0)
		addr.addr16=0xFFFD;
	return addr;
}
bool E180::strNetKeyToByte(String str,uint8_t *out)
{
	uint8_t buf[32];
	size_t len;
	str.toUpperCase();
	str.trim();
	int ret = HexStringToBytes((char*)str.c_str(),buf,&len);
	if(ret==0)
	{
		if(len==16)
		{
			memcpy(out,buf,len);
			return true;
		}
	}
	return false;
}
int E180::HexStringToBytes(char *hexStr,uint8_t *output,size_t *outputLen) //ref  https://gist.github.com/xsleonard/7341172
{
  size_t len = strlen(hexStr);
  if (len % 2 != 0) {
    return -1;
  }
  size_t finalLen = len / 2;
  *outputLen = finalLen;
  for (size_t inIdx = 0, outIdx = 0; outIdx < finalLen; inIdx += 2, outIdx++) {
    if ((hexStr[inIdx] - 48) <= 9 && (hexStr[inIdx + 1] - 48) <= 9) {
      goto convert;
    } else {
      if ((hexStr[inIdx] - 65) <= 5 && (hexStr[inIdx + 1] - 65) <= 5) {
        goto convert;
      } else {
        *outputLen = 0;
        return -1;
      }
    }
  convert:
    output[outIdx] =
        (hexStr[inIdx] % 32 + 9) % 25 * 16 + (hexStr[inIdx + 1] % 32 + 9) % 25;
  }
  output[finalLen] = '\0';
  return 0;
}
String E180::hexToString(uint8_t *data,uint8_t len)
{
	String out="";
	for(uint8_t i=0;i<len;i++)
	{
		if(data[i]<16)
			out+="0";
		out+= String(data[i],16);	
	}
	out.toUpperCase();
	return out;
}
