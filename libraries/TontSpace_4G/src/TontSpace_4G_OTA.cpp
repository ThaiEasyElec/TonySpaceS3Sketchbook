#include "TontSpace_4G_OTA.h"

void OTAStatus_(String data){}
Tony4G_OTA::Tony4G_OTA()
{
	OTAStatus = OTAStatus_;
	ota_size = OTA_BUFFER_SIZE;
}
Tony4G_OTA::~Tony4G_OTA()
{
	
}

bool Tony4G_OTA::updateFirmware(String url)
{
	String tempStr;
	Serial.println("########## OTA Process ##########");
	Serial.print("DownloadFirmware: ");
	OTAStatus("Download...");
	int ret = httpOAT.setURL(url);
	if(ret==false)
	{
		Serial.println("Fail");
		return false;
	}
	Serial.println("Loading...");
	OTAStatus("Loading...Please Wait...");
	ret = httpOAT.get();
	Serial.print("DownloadFirmware: ");
	if(ret==200)
	{
		Serial.println("Finish");
		OTAStatus("DownloadFirmware: Finish");
		Serial.print("Firware Size: ");
		size_t updateSize = httpOAT.respSize();
		Serial.print(updateSize);
		Serial.println(" Bytes");
		OTAStatus("Firware Size: "+String(updateSize)+" Bytes");
		bool rturn = updateFlash(updateSize);
		Serial.println("####################");
		return(rturn);
	}
	else
	{
		OTAStatus("DownloadFirmware: Fail");
		Serial.println("Fail");
	}
	return false;
}
bool Tony4G_OTA::updateFlash(size_t updateSize)
{
  if (Update.begin(updateSize)) 
  {      
    //uint8_t buff[OTA_BUFFER_SIZE];
	uint8_t *buff;
	if(psramFound())
	{
		ota_size = OTA_PSRAM_BUFFER_SIZE;
		buff = (uint8_t *)ps_calloc(ota_size, sizeof(uint8_t) );		
	}
	else
	{
		buff = (uint8_t *)calloc(ota_size, sizeof(uint8_t) );
	}
	if(buff==NULL)
	{
		Serial.println("OTA Initial Memory Fail..");
		OTAStatus("OTA Initial Memory Fail..");
		return (false);
	}
	size_t s,s2=0;
	uint8_t  pv=0xFF,sv;
	unsigned long tStart = millis();
    while(s = httpOAT.read(buff,ota_size))
    {
        sv = map(s2,0,updateSize,0,100);
		if(pv!=sv)
		{
			Serial.print("Progress: ");
			Serial.print(sv);
			Serial.println(" %");
			pv=sv;
			OTAStatus("Progress: " + String(sv));
		}
        s2 += Update.write(buff,s);
		if(millis() - tStart>=(1000*60*10))
		{
			ESP.restart();
		}
    } 
    Serial.println("\r\nFinish!!!");
	OTAStatus("Finish...");
	if (Update.end()) 
	{
			Serial.println("OTA done!");
			if (Update.isFinished()) 
			{
				Serial.println("Update successfully completed.");
				OTAStatus("Update successfully completed.");
				httpOAT.clearMemory();
				free(buff);
				return true;
				// ESP.restart();
			}
			else 
			{
				Serial.println("Update not finished? Something went wrong!");
				OTAStatus("Update not finished");
			}
    }
    else 
	{
		OTAStatus("Error Occurred. Error");
         Serial.println("Error Occurred. Error #: " + String(Update.getError()));
		Serial.println("ClearMem:" +httpOAT.clearMemory()?"OK":"Fail");
	}
		free(buff);
		httpOAT.clearMemory();
		Serial.println("ClearMem:" +httpOAT.clearMemory()?"OK":"Fail");
   }
   else
   {
	   OTAStatus("Not enough space to begin OTA");
      Serial.println("Not enough space to begin OTA");
	  httpOAT.clearMemory();
   }
   
   return false;
}

