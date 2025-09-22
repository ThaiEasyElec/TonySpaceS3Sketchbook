#ifndef TontSpace_4G_HTTP_h
#define TontSpace_4G_HTTP_h

#include "Arduino.h"
#include <Stream.h>
#include "TonyS_S3.h"
#include "TontSpace_4G.h"
#include "TontSpace_4G_def.h"
#include "TontSpace_4G_SER.h"
#include "TontSpace_4G_FILE.h"

#define HTTP_STORAGE 	UFS
#define HTTP_PATH 		"http.temp"

class Tony4G_HTTP
{   
public:
	Tony4G_HTTP();
	~Tony4G_HTTP();
	bool setURL(String url,bool respHeader=false);
	int get();
	size_t respSize();
	size_t read(uint8_t *data,size_t buffSize);
	bool clearMemory();
	int  post(uint8_t *data,size_t len);
	void (*callback)(uint8_t *data,size_t size,bool finish);

private:
		Tony4G_FILE httpFile;
		size_t readTail;
		int httphandle;
};




























#endif
