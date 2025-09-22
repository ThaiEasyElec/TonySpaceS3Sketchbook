#ifndef TontSpace_4G_GNSS_h
#define TontSpace_4G_GNSS_h

#include "Arduino.h"
#include <Stream.h>
#include "TonyS_S3.h"
#include "TontSpace_4G.h"
#include "TontSpace_4G_def.h"
#include "TontSpace_4G_SER.h"



class Tony4G_GNSS
{   
public:
	Tony4G_GNSS();
	~Tony4G_GNSS();
	bool turnOn(bool onoff);
	String getLocation(void);
	String Latitude;
	String Longitude;
	

private:

};

extern Tony4G_GNSS LTE_GNSS;



























#endif
