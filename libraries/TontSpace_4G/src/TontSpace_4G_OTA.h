#ifndef TontSpace_4G_OTA_h
#define TontSpace_4G_OTA_h

#include "Arduino.h"
#include <Stream.h>
#include "TonyS_S3.h"
#include "TontSpace_4G.h"
#include "TontSpace_4G_def.h"
#include "TontSpace_4G_SER.h"
#include "TontSpace_4G_FILE.h"
#include "TontSpace_4G_HTTP.h"
#include <Update.h>

#define OTA_BUFFER_SIZE 1024
#define OTA_PSRAM_BUFFER_SIZE 1024*100

class Tony4G_OTA
{   
public:
	Tony4G_OTA();
	~Tony4G_OTA();
	bool updateFirmware(String url);
	void (*OTAStatus)(String data);
private:
	bool updateFlash(size_t updateSize);
	Tony4G_HTTP httpOAT;
	size_t ota_size;

};




























#endif
