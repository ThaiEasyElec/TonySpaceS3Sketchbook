#include "TonyS_S3.h"
#include "TonySpace_ZE03.h"

void setup() {
	Serial.begin(115200);
	Tony.begin(); 
	TonyZE03.setSlot(SLOT2);
	
}

void loop() 
{
	Serial.print("NH3: ");
	Serial.print(TonyZE03.read());
	Serial.println(" ppm");
	delay(500);
}
