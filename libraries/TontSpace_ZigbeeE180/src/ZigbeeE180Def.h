#ifndef ZigbeeE180_DEF_h
#define ZigbeeE180_DEF_h


#define FRAME_HEAD 	0x55
#define ADDR_HEAD 		0
#define ADDR_LEN 		1
#define ADDR_TYPE_CMD 	2
#define ADDR_CMD_CODE 	3
#define ADDR_DATA		4

#define DIR_C2S		0x00
#define DIR_S2C		0x01

#define ZB_NULL			0xFF
//NETWORK_STATUS
#define NO_NETWORK		0x00
#define NETWORKED		0x01
#define NETWORK_CONF	0x02

//CMD_TYPE
//CMD_TYPE input/feedback
#define TYPE_CMD_ERROR 	0xFF //local configuration commands
#define TYPE_CFG 		0x00 //local configuration commands
#define TYPE_ZDO_REQ 	0x01 //network management commands
#define TYPE_ZCL_SEND	0x02 //ZCL sends commands

//CMD_TYPE asynchronous command
#define TYPE_NOTIFY		0x80 //system notification command
#define TYPE_ZDO_RSP	0x81 //network management back
#define TYPE_ZCL_IND	0x82 //ZCL receives commands
#define TYPE_SEND_CNF	0x8F //send confirmation

//CMD Code --> TYPE_CFG
#define CFG_STATUS				0x00
//CFG_STATUS NetStatus 
	#define NETWORK_OK 				0x00
	#define NETWORK_FAIL 			0xFF
	#define DEV_TYPE_CORODINATOR	0x00
	#define DEV_TYPE_ROUTER			0x01
	#define DEV_TYPE_ENDDEVICE		0x02
	
#define CFG_START_NETWORK			0x02
#define CFG_STOP_NETWORK			0x03
#define CFG_RESET					0x04
	#define MOD_RESET				0
	#define MOD_OFF_NET				1
	#define MOD_FACTORY_RESET		2
#define CFG_NODE_TYPE				0x05
#define CFG_RW_TRANSMIT_POWER		0x0D
	#define TRANS_READ				0x00
	#define TRANS_WRITE				0x01
	
#define CFG_READ_LOCAL_PROPETIES	0x10
#define CFG_WRITE_LOCAL_PROPETIES	0x11
#define CFG_READ_ADDRESS_TABLE		0x22

#define CFG_CO_CONFIG		0x1F
	#define CFG_CO_READ		0x00
	#define CFG_CO_WRITE		0x00

 	
//CMD Code --> TYPE_NOTIFY
#define DEV_STARTUP 			0x00
#define NETWORK_CHANGE			0x01
#define NETWORK_ACCESS_TIME		0x02
#define DETECT_NODE_ACCESS		0x03
#define SHORT_ADDR_NOTIF		0x04
#define DEV_INFO_NOTIF			0x05
#define DEV_EXIT_NETWORK		0x06
#define SYS_DEBUG_MSG			0x0F
 
// TYPE_ZDO_REQ network management commands
#define GET_NODE_16_ADDR		0x00
#define GET_NODE_64_ADDR		0x01

//TYPE_ZDO_RSP network management Call back

//TYPE_ZCL_SEND ZCL sends commands
#define ZCL_SEND_CMD	0x0F

// TYPE_SEND_CNF send confirmation
#define CNF_GET_ADDR 			0x01


#endif
