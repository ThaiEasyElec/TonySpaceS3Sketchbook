#include "TontSpace_4G_HTTP.h"

void http_null_(uint8_t *data,size_t size,bool finish){}

Tony4G_HTTP::Tony4G_HTTP()
{
	callback = http_null_;
}
Tony4G_HTTP::~Tony4G_HTTP()
{
	
}
bool Tony4G_HTTP::setURL(String url,bool respHeader)
{
	String str;
	atResp res;
	str = "AT+QHTTPCFG=\"responseheader\","+String(respHeader);
	LTE.ser.println(str);
	res = LTE.ser.waitString("OK",2000);
	if(res.id==0)
	{
		str = "AT+QHTTPURL="+String(url.length())+",80";
		LTE.ser.println(str);
		res = LTE.ser.waitString("CONNECT",2000);
		if(res.id==0)
		{
			LTE.ser.print(url);
			res = LTE.ser.waitString("OK",2000);
			if(res.id==0)
				return true;
		}
	}
	return false;
}
int Tony4G_HTTP::get()
{
	String storage_str[3]={"UFS","RAM","SD"};
	String str;
	atResp res;
	str = "AT+QHTTPGET=80";
	LTE.ser.println(str);
	res = LTE.ser.waitString("OK",80000);
	if(res.id==0)
	{
		res = LTE.ser.waitString("+QHTTPGET",8000);
		if(res.id==0)
		{
			int index = res.data.indexOf(",");
			int index2 = res.data.indexOf(",",index+1);
			if(index2==-1)
				index2=res.data.length();
			int resp = res.data.substring(index+1,index2).toInt();
			if(resp==200)
			{
				//Serial.print("File size: ");
				//Serial.println(res.data.substring(index2+1));
				httpFile.del(HTTP_STORAGE,HTTP_PATH);
				str = "AT+QHTTPREADFILE=\""+ String(storage_str[HTTP_STORAGE])+ ":"+ String(HTTP_PATH)+"\",80";
				LTE.ser.println(str);
				res = LTE.ser.waitString("OK",2000);
				if(res.id==0)
				{
					readTail = 0;
					res = LTE.ser.waitString("+QHTTPREADFILE: 0",(1000*60)*3);
					if(res.id==0)
					{	//Serial.println("Read Resp:");
						//Serial.println(res.data);
						return resp;
					}
				}
				else
				{
					Serial.println("Noresp!!");
				}
			}
			return resp;
		}
	}
	return 0;
}
size_t Tony4G_HTTP::read(uint8_t *data,size_t buffSize)
{
	if(readTail >= httpFile.fileSize(HTTP_STORAGE,HTTP_PATH))
		return 0 ;
	httphandle = httpFile.open(HTTP_STORAGE,HTTP_PATH);
	httpFile.seek(httphandle,readTail);
	size_t r = httpFile.read(httphandle,data,buffSize);
	readTail += r; 
	httpFile.close(httphandle);
	return r;
}
size_t Tony4G_HTTP::respSize()
{
	return httpFile.fileSize(HTTP_STORAGE,HTTP_PATH);
}
bool Tony4G_HTTP::clearMemory()
{
	return httpFile.del(HTTP_STORAGE,HTTP_PATH);
}
int Tony4G_HTTP::post(uint8_t *data,size_t len)
{
	String storage_str[3]={"UFS","RAM","SD"};
	String str;
	atResp res;
	str = "AT+QHTTPPOST="+String(len)+",80,80"; //AT+QHTTPPOST=20,80,80
	LTE.ser.println(str);
	res = LTE.ser.waitString("CONNECT",80000);
	if(res.id==0)
	{
		LTE.ser.write(data,len);
		res = LTE.ser.waitString("OK",80000);
		if(res.id==0)
		{
			
			res = LTE.ser.waitString("+QHTTPPOST:",80000);//+QHTTPPOST: 0,200,445
			if(res.id==0)
			{
				
				int index = res.data.indexOf(",");
				int index2 = res.data.indexOf(",",index+1);
				if(index2==-1)
					index2=res.data.length();
				int resp = res.data.substring(index+1,index2).toInt();
				if(resp==200)
				{
					
					httpFile.del(HTTP_STORAGE,HTTP_PATH);
					str = "AT+QHTTPREADFILE=\""+ String(storage_str[HTTP_STORAGE])+ ":"+ String(HTTP_PATH)+"\",80";
					LTE.ser.println(str);
					res = LTE.ser.waitString("OK",2000);
					if(res.id==0)
					{
						readTail = 0;
						res = LTE.ser.waitString("+QHTTPREADFILE: 0",(1000*60)*3); 
						if(res.id==0)
							return resp;
					}
					else
					{
						Serial.println("Noresp!!");
					}
				}
				return resp;
			}	
		}
	}
	return(0);
}
