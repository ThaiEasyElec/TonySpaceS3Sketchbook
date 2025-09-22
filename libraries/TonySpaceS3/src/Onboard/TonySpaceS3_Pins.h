// V.TS003
#ifndef TonySpaceS3_Pins_h
#define TonySpaceS3_Pins_h

// Mapping of analog pins (AIO)
static const uint8_t AIO0 = 100; 
static const uint8_t AIO1 = 101; 
static const uint8_t AIO2 = 102; 
static const uint8_t AIO3 = 103; 
static const uint8_t AIO4 = 104; 
static const uint8_t AIO5 = 105; 
static const uint8_t AIO6 = 106; 
static const uint8_t AIO7 = 107; 	
static const uint8_t AIO8 = 108; 	
static const uint8_t AIO9 = 109; 	
static const uint8_t AIO10 = 110; 	
static const uint8_t AIO11 = 111; 	



// Mapping of digital pins (IO)
static const uint8_t IO0 = 1;  
static const uint8_t IO1 = 2;  
static const uint8_t IO2 = 3;  
static const uint8_t IO3 = 4;  
static const uint8_t IO4 = 5;   
static const uint8_t IO5 = 6;   
static const uint8_t IO6 = 7; 	
static const uint8_t IO7 = 14; 	
static const uint8_t IO8 = 21; 	
static const uint8_t IO9 = 38; 	
static const uint8_t IO10 = 39;  
static const uint8_t IO11 = 40; 

static const uint8_t IO_CS =   10; 
static const uint8_t IO_MOSI = 11;  
static const uint8_t IO_MISO = 13;  
static const uint8_t IO_CLK =  12;  

static const uint8_t IO_SDA = 8;  
static const uint8_t IO_SCL = 9;

static const uint8_t IO12 = 45;// LED_BUILTIN
static const uint8_t IO13 = 46; // ON-OFF Board's Power
static const uint8_t IO14 = 42; // RESET IO_EXPANDER
static const uint8_t IO15 = 47; // ON-OFF Relay 1
static const uint8_t IO16 = 48; // ON-OFF Relay 2

#define  RX0  		    44   
#define  TX0  		    43  
#define  RX1  		    15   
#define  TX1  		    16   
#define  RX2  		    17   
#define  TX2  		    18 

#define  LED_BUILTIN    	  IO12   //  Pin IO12 = LED Build in
#define  POWER_PIN      	  IO13   //  Pin IO13 = ON-OFF Power
#define  powerPin       	  IO13  
#define  RESET_EXTENSION_PORT IO14   //  Pin IO14 = Reset STM32
#define  resetEXTENSION_PORT  IO14   //  Pin IO14 = Reset STM32

static const uint8_t Relay_1 = IO15; // ON-OFF Relay 1
static const uint8_t Relay_2 = IO16; // ON-OFF Relay 2

#define  SLOT1    		1
#define  SLOT1_U    	2
#define  SLOT2    		3
#define  SLOT2_U    	4
#define  SLOT3    		5
#define  SLOT3_U    	6
#define  SLOT4    		7
#define  SLOT4_U    	8
#define  SLOT5    		9
#define  SLOT5_U    	10
#define  SLOT6    		11
#define  SLOT6_U    	12

static const uint8_t getPinIO[13] = {0,IO0,IO1,IO2,IO3,IO4,IO5,IO6,IO7,IO8,IO9,IO10,IO11};
static const uint8_t getPinAIO[13] = {0,AIO0,AIO1,AIO2,AIO3,AIO4,AIO5,AIO6,AIO7,AIO8,AIO9,AIO10,AIO11};

#endif /* TonySpace_Pins_h */
