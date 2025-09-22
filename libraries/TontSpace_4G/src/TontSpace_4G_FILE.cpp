#include "TontSpace_4G_FILE.h"

const String storage_str[3]={"UFS","RAM","SD"};

Tony4G_FILE::Tony4G_FILE()
{
	
}
Tony4G_FILE::~Tony4G_FILE()
{
	
}
size_t Tony4G_FILE::getTotalSpace(uint8_t storage)
{
	return spaceInfo(storage,false);
}
size_t Tony4G_FILE::getFreeSpace(uint8_t storage)
{
	return spaceInfo(storage,true);
}
size_t Tony4G_FILE::spaceInfo(uint8_t storage,bool mode) // false = Totalspace,true = free spaceInfo
{
	String str;
	atResp res;
	str = "AT+QFLDS=\""+storage_str[storage]+"\"";
	
	LTE.ser.println(str);
	res = LTE.ser.waitString("+QFLDS:",5000);
	if(res.id==0)
	{
		int indx1 = res.data.indexOf(" ");
		int indx2 = res.data.indexOf(",");
		LTE.ser.waitString("OK",5000);
		if(mode) // free space
			return res.data.substring(indx1+1,indx2).toInt();
		else // total space
			return res.data.substring(indx2+1).toInt();
	}
	return 0;
}
String Tony4G_FILE::getfileInfo(uint8_t storage,String path)
{
	//AT+QFLST="RAM:http.temp"
	String str;
	atResp res;
	str = "AT+QFLST=\"" + storage_str[storage] + ":" + path + "\"";
	LTE.ser.println(str);
	String respStr[3] = {"OK","+QFLST:","+CME ERROR: 417"};
	str = "";
	do
	{
		res = LTE.ser.waitString(respStr,3,5000);
		if(res.id==1)
		{
			int indx1 = res.data.indexOf("\"");
			int indx2 = res.data.indexOf("\"",indx1+1);
			int indx3 = res.data.indexOf(",");
			str += res.data.substring(indx1+1,indx2);
			str += ",";
			str += res.data.substring(indx3+1);
			str += "\r\n";
			//Serial.println(res.data);
		}
		if(res.id==2)
			return "File not found";
	}
	while(res.id!=0);
	return str;
	
}
size_t Tony4G_FILE::fileSize(uint8_t storage,String path)
{
	String str = getfileInfo(storage, path);
	int indx = str.indexOf(",");
	if(indx!=-1)
	{
		return str.substring(indx+1).toInt();
	}
	return 0;
}
bool Tony4G_FILE::del(uint8_t storage,String path)
{
	//AT+QFDEL="RAM:*"
	String str;
	atResp res;
	str = "AT+QFDEL=\"" + storage_str[storage] + ":" + path + "\"";
	LTE.ser.println(str);
	res = LTE.ser.waitString("+QFLDS:",5000);
	if(res.id==0)
	{
		return true;
	}
	return false;
}
int Tony4G_FILE::open(uint8_t storage,String path,uint8_t mode)
{
	int handle=0;
	String str;
	atResp res;
	str = "AT+QFOPEN=\"" + storage_str[storage] + ":" + path + "\","+String(mode);
	LTE.ser.println(str);
	res = LTE.ser.waitString("+QFOPEN:",2000);
		if(res.id==0)
		{
			int index = res.data.indexOf(" ");
			handle = res.data.substring(index+1).toInt(); 
		}
	LTE.ser.waitString("OK",2000);
	return handle;
}
size_t Tony4G_FILE::read(int handle,uint8_t *buf,size_t length)
{
	String str;
	atResp res;
	size_t s=0;
	str = "AT+QFREAD="+String(handle)+","+String(length);
	LTE.ser.println(str);
	res = LTE.ser.waitString("CONNECT",2000);
	if(res.id==0)
	{
		int indx = res.data.indexOf(" ");
		s	= res.data.substring(indx).toInt();
		//LTE.ECser.read(); //clear \r\n 
		//LTE.ser.readStringUntil(0x0A);
		LTE.ser.readBytes(buf,s);
	}
	LTE.ser.waitString("OK",2000);
	return s;
}
bool Tony4G_FILE::close(int handle)
{
	String str;
	atResp res;
	str = "AT+QFCLOSE="+String(handle);
	LTE.ser.println(str);
	res = LTE.ser.waitString("OK",2000);
	if(res.id==0)
	{
		return true;
	}
	return false;
}
bool Tony4G_FILE::seek(int handle,size_t offset,uint8_t position)
{
	String str;
	atResp res;
	str = "AT+QFSEEK="+String(handle)+","+String(offset)+","+String(position);
	LTE.ser.println(str);
	res = LTE.ser.waitString("OK",2000);
	if(res.id==0)
	{
		return true;
	}
	return false;
}

