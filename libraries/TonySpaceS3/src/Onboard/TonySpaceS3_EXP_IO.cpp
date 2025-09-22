#include "TonySpaceS3_EXP_IO.h"

TonySpaceS3_EXP_IO expio;

TonySpaceS3_EXP_IO::TonySpaceS3_EXP_IO()
{
	
}
bool TonySpaceS3_EXP_IO::begin(uint8_t addr)
{
	
	realIO.digitalwrite(RESET_EXTENSION_PORT,LOW);
	delay(100);
	realIO.digitalwrite(RESET_EXTENSION_PORT,HIGH);
	delay(100);
	Addr_ = addr;
	//return deviceAvailable(Addr_);
	return deviceAvailableTout(Addr_,500);
}
bool TonySpaceS3_EXP_IO::deviceAvailable(uint8_t addr)
{
	 Wire.beginTransmission(addr);
     if(Wire.endTransmission()==0)
		 return true;
	return false;
}
bool TonySpaceS3_EXP_IO::deviceAvailableTout(uint8_t addr,unsigned long tout)
{
	unsigned long pv = millis();
	do{
		if(deviceAvailable(addr))
			return true;
	}while(millis()-pv<tout);
	return false;
}

//######################  GPIO Funtion  ######################
void TonySpaceS3_EXP_IO::pinmode(uint8_t pin ,uint8_t type)
{
	if(pin<100)
		return;
	
	uint8_t cmd[4]={ADDR_PINMODE,pin-100,0,0};
	switch(type)
	{
		case INPUT:
		  cmd[2] = MODE_INPUT; 
		break;
		case OUTPUT:
		  cmd[2] = MODE_OUTPUT; 
		break;
		case INPUT_PULLUP:
		  cmd[2] = MODE_INPUT_PULLUP; 
		break;
		case INPUT_PULLDOWN:
		  cmd[2] = MODE_INPUT_PULLDOWN; 
		break;
		 case OUTPUT_OPEN_DRAIN :
		  cmd[2] = MODE_OUTPUT_OPEN_DRAIN; 
		break;
		 case INPUT_ANALOG :
		  cmd[2] = MODE_INPUT_ANALOG; 
		break;
	}
	writeReg(cmd,4);
}
void TonySpaceS3_EXP_IO::digitalwrite(uint8_t pin,uint8_t value)
{
	if(pin<100)
		return;
	uint8_t cmd[4]={ADDR_DIGITAL_W,pin-100,LOW,0};
	if(value)
		cmd[2]=HIGH;
	writeReg(cmd,4);
}
bool TonySpaceS3_EXP_IO::digitalread(uint8_t pin)
{
	uint8_t ret=0;
	if(pin<100)
		return 0;
	uint8_t cmd[4]={ADDR_DIGITAL_R,pin-100,0,0};
	writeReg(cmd,4);
	readReg(&ret,1);
	return ret;
}

//######################  ANALOG Funtion  ######################
void TonySpaceS3_EXP_IO::analogwrite(uint8_t pin , uint8_t value)
{
	if(pin<100)
		return;
   uint8_t cmd[4]={ADDR_ANALOG_W,pin-100,value,0};
   writeReg(cmd,4);
}
void TonySpaceS3_EXP_IO::analogwritefrequency(uint16_t freq)
{
	uint8_t cmd[4]={ADDR_ANALOG_W_FREQ,0,0,0};
	cmd[2] = freq>>8;
	cmd[1] = freq&0x00FF;
	writeReg(cmd,4);
}
int TonySpaceS3_EXP_IO::analogread(uint8_t pin)
{
	if(pin<100)
		return 0;
	uint8_t ret[2];
	uint8_t cmd[4]={ADDR_ANALOG_R,pin-100,0,0};
	writeReg(cmd,4);
	readReg(ret,2);
	return ret[1]<<8|ret[0];
	
}
void TonySpaceS3_EXP_IO::analogreadresolution(uint8_t value)
{
	uint8_t cmd[4]={ADDR_ANALOG_Resolution,value,0,0};
	writeReg(cmd,4);
}
//######################  SERIAL Funtion  ######################
void TonySpaceS3_EXP_IO::serialBegin(uint8_t ch,unsigned long baud,uint32_t  config)
{
	char conf=-1;
	uint32_t esp_conf[10]={SERIAL_8N1,SERIAL_8N2,SERIAL_7E1,SERIAL_8E1,SERIAL_7E2,SERIAL_8E2,SERIAL_7O1,SERIAL_8O1,SERIAL_7O2,SERIAL_8O2 };
	int8_t exp_conf[10]={MODE_SERIAL_8N1,MODE_SERIAL_8N2,MODE_SERIAL_7E1,MODE_SERIAL_8E1,MODE_SERIAL_7E2,MODE_SERIAL_8E2,MODE_SERIAL_7O1,MODE_SERIAL_8O1,MODE_SERIAL_7O2,MODE_SERIAL_8O2};
	for(uint8_t i=0;i<10;i++)
	{
		if(config == esp_conf[i])
		{
			conf = i;
			break;
		}
	}
	if(conf == -1)
	{
		Serial.println("Serial Config is not support");
		return;
	}
	uint8_t dat[8]={ADDR_SERIAL_BEGIN,ch,exp_conf[conf],0};
	dat[4] = baud>>24;
	dat[5] = (baud>>16)&0x00FF;
	dat[6] = (baud>>8)&0x00FF;
	dat[7] =  baud&0x00FF;
	writeReg(dat,8);
}
size_t TonySpaceS3_EXP_IO::serialWrite(uint8_t ch,uint8_t *dat,size_t len)
{
	size_t cnt=0;
	uint8_t cmd[4]={ADDR_SERIAL_WRITE,ch,0,len&0xFF};
	int r = len/I2C_MAX_W;
	int m = len%I2C_MAX_W;
	//Serial.printf("R=%d m=%d\r\n",r,m);
	for(size_t i=0;i<r;i++)
	{
		//while(!deviceAvailable(Addr_)){}
		if(!deviceAvailableTout(Addr_))
			return 0;
		cmd[3]=I2C_MAX_W;
		writeReg2(cmd,4,dat+cnt,I2C_MAX_W);
		cnt += I2C_MAX_W;
	}
	if(!deviceAvailableTout(Addr_))
			return 0;
	if(m>0)
	{
		cmd[3]=m;
		writeReg2(cmd,4,dat+cnt,m);
		cnt +=m;
	}
	return cnt;
}
size_t TonySpaceS3_EXP_IO::serialAvailable(uint8_t ch)
{
  size_t val;
  uint8_t ret[2];
  uint8_t cmd[4]={ADDR_SERIAL_AVAILABLE,ch,0,0};
  writeReg(cmd,4);
  readReg(ret,2);
  val = ret[1]<<8|ret[0];
  if(val>2048)
	  val=0;
  return val;
}
size_t TonySpaceS3_EXP_IO::serialReadBytes(uint8_t ch,uint8_t *dat,size_t len)
{
	size_t cnt=0;
	uint8_t cmd[4]={ADDR_SERIAL_READ,ch,0,0};
	 
	int r = len/I2C_MAX_R;
	int m = len%I2C_MAX_R;
	for(size_t i=0;i<r;i++)
	{
		if(!deviceAvailableTout(Addr_))
			return 0;
		
		cmd[3]=I2C_MAX_R;
		readReg2(cmd,4,dat+cnt,I2C_MAX_R);
		cnt += I2C_MAX_R;
	}
	if(!deviceAvailableTout(Addr_))
			return 0;
	if(m>0)
	{
		cmd[3]=m;
		readReg2(cmd,4,dat+cnt,m);
		cnt +=m;
	}
	return cnt;
 
}
int TonySpaceS3_EXP_IO::serialPeek(uint8_t ch)
{
  uint8_t ret[2];
  uint8_t cmd[4]={ADDR_SERIAL_PEEK,ch,0,0};
  writeReg(cmd,4);
  readReg(ret,1);
  return ret[0];
}
void TonySpaceS3_EXP_IO::serialFlush(uint8_t ch)
{
	uint8_t cmd[4]={ADDR_SERIAL_FLUSH,ch,0,0};
	writeReg(cmd,4);
}
void TonySpaceS3_EXP_IO::serialEnd(uint8_t ch)
{
	uint8_t cmd[4]={ADDR_SERIAL_END,ch,0,0};
	writeReg(cmd,4);
}


//######################  I2C Control Device  ######################
bool TonySpaceS3_EXP_IO::writeReg(uint8_t *data,size_t len)
{
	unsigned long oldclk = Wire.getClock();
	Wire.setClock(I2C_EXPIO_CLK);
	Wire.beginTransmission(Addr_);
	Wire.write(data,len);
	if( Wire.endTransmission(true)==0)
	{
		Wire.setClock(oldclk);
		return true;
	}
  Serial.println("I2C Error");
  Wire.setClock(oldclk);
  return false;
}
bool TonySpaceS3_EXP_IO::writeReg2(uint8_t *dat1,size_t len1,uint8_t *dat2,size_t len2)
{
  unsigned long oldclk = Wire.getClock();
  Wire.setClock(I2C_EXPIO_CLK);
  Wire.beginTransmission(Addr_);
  Wire.write(dat1,len1);
  Wire.write(dat2,len2);
  if( Wire.endTransmission(true)==0)
  {
	Wire.setClock(oldclk);
    return true;
  }
  Serial.println("I2C Error");
  Wire.setClock(oldclk);
  return false;
}

bool TonySpaceS3_EXP_IO::readReg(uint8_t *data,size_t len)
{
	unsigned long oldclk = Wire.getClock();
	Wire.setClock(I2C_EXPIO_CLK);
	uint8_t bytesReceived = Wire.requestFrom(Addr_, len);
	if((bool)bytesReceived)
    {
        Wire.readBytes(data, bytesReceived);
		Wire.setClock(oldclk);
        return true;
    }
	 Wire.setClock(oldclk);
	 return false;
}
bool TonySpaceS3_EXP_IO::readReg2(uint8_t *dattx,size_t lentx,uint8_t *datrx,size_t lenrx)
{
	unsigned long oldclk = Wire.getClock();
	Wire.setClock(I2C_EXPIO_CLK);
	Wire.beginTransmission(Addr_);
	Wire.write(dattx,lentx);
	if( Wire.endTransmission(true)==0)
	{
		uint8_t bytesReceived = Wire.requestFrom(Addr_, lenrx);
		if((bool)bytesReceived)
		{
			Wire.readBytes(datrx, bytesReceived);
			Wire.setClock(oldclk);
        return true;
		}
	}
	Wire.setClock(oldclk);
	return false;
}


