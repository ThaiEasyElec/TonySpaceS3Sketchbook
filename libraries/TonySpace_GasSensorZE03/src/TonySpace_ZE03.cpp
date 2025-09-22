#include "TonySpace_ZE03.h"




#if !defined(NO_GLOBAL_INSTANCES) && !defined(NO_GLOBAL_SERIAL)
TONY_ZE03 TonyZE03;
#endif


TONY_ZE03::TONY_ZE03()
{
}

void TONY_ZE03::setSlot(uint8_t slot)
{
	
	if(slot<= SLOT3_U)
	{
		Serial1.begin(SERIAL_ZE03_BAUD,SERIAL_8N1,RX1,TX1);
		Serial1.setRxBufferSize(SERIAL_ZE03_SIZE_RX);
		ser = &Serial1;
	}	
	else
	{
		Serial2.begin(SERIAL_ZE03_BAUD,SERIAL_8N1,RX2,TX2);
		Serial2.setRxBufferSize(SERIAL_ZE03_SIZE_RX);
		ser = &Serial2;
	}	
}
int16_t TONY_ZE03::read(void)
{
	if(ser->available())
	{
		for(size_t s=0;s<ser->available();s++)
		{
			ser->read();
		}
	}
	
	//ser->flush();
	unsigned long pv_waitTout = millis();
	do{
		if(ser->available())
		{
			uint8_t dat = ser->read();
			if(dat == 0xFF)
			{
				 if(!waitTout(10))
					 return -1;
				if(ser->peek() == 0x86)
				{
					memset(dataBuf,0,ZE03_BUFF_SIZE);
					dataBuf[0] = dat;
					uint8_t lenRead = ser->readBytes(dataBuf+1,8);
					if(lenRead == 8)
					{
							//printHEX(dataBuf,9);
						    uint8_t chk = checkSum(dataBuf,9);
							/*Serial.print("CHK: ");
							Serial.print(chk,HEX);
							Serial.println();
							*/
							if(dataBuf[8] == chk)
							{
								uint16_t val = 0;
								val = dataBuf[2]<<8;
								val |= dataBuf[3];
								return val;
							}
							else
								Serial.println("ZE03 CHECK SUM Error");
					}
					else
						Serial.println("ZE03 Data Length Error");
					return 100;
				}
			}
		}
		
	}
	while(millis()-pv_waitTout<ZE03_READ_TOUT);
	return -1;
}
void TONY_ZE03::printHEX(uint8_t *data,size_t len)
{
	for(size_t i=0;i<len;i++)
	{
		uint8_t d = data[i];
		if(d<16)
			Serial.print("0");
		Serial.print(d,HEX);
		if(i!=len-1)
			Serial.print(" ");
	}
	Serial.println();
}
uint8_t TONY_ZE03::checkSum(uint8_t *data,uint8_t len)
{
	uint8_t j,tempq=0;
	data +=1;
	for(j=0;j<(len-2);j++)
	{
		tempq += *data;
		data++;
	}
	tempq = (~tempq)+1;
	return tempq;
}
bool TONY_ZE03::waitTout(unsigned long tout )
{
	unsigned long pv_waitTout = millis();
	do{
		if(ser->available()>0)
			return true;
	}
	while((millis()-pv_waitTout)<tout);
	return false;
}