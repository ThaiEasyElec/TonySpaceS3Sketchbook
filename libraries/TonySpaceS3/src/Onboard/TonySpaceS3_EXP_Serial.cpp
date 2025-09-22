#include "TonySpaceS3_EXP_Serial.h"



TonySpaceS3_EXP_SERIAL::TonySpaceS3_EXP_SERIAL(uint8_t ch)
{
	ch_ = ch;
}
void TonySpaceS3_EXP_SERIAL::begin(unsigned long baud, uint32_t config)
{
	expio.serialBegin(ch_,baud,config);	
}
int TonySpaceS3_EXP_SERIAL::read()
{
	if(expio.serialAvailable(ch_)==0)
		return -1;
	uint8_t ret;
	expio.serialReadBytes(ch_,&ret,1);
	return ret;
} 
size_t TonySpaceS3_EXP_SERIAL::readBytes(uint8_t *buffer, size_t length)
{
	return expio.serialReadBytes(ch_,buffer,length);
}
size_t TonySpaceS3_EXP_SERIAL::write(uint8_t c)
{
	return expio.serialWrite(ch_,&c,1);
}
size_t TonySpaceS3_EXP_SERIAL::write(uint8_t *c,size_t len)
{
	return expio.serialWrite(ch_,c,len);
}

int TonySpaceS3_EXP_SERIAL::available()
{
	return expio.serialAvailable(ch_);
}
int TonySpaceS3_EXP_SERIAL:: peek()
{
	return expio.serialPeek(ch_);
}
void TonySpaceS3_EXP_SERIAL::flush()
{
	expio.serialFlush(ch_);
}
void TonySpaceS3_EXP_SERIAL::end()
{
	expio.serialEnd(ch_);
}

