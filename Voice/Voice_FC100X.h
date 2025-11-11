//****************************************
//   PROJECT NAME :  FC100X downloader
//   PROJECT CODE :  
//
//   PART NAME    :  FC100X.h
//   VERSION      :  V 1.00.00
//
//   START   DATE :  
//   END     DATE :  
//
//   COTROLLER    :  ATmega8 [ATMEL]
//   CLOCK FREQ.  :  16.000 MHZ
//   Compiler     :  WinAVR
//
//
//   PROGRAMMER   :  
//
////////////////////////////////////
// - Description -
//
//
//
//=======================================================================================================================


//===============================================================
// FC100X interface
//===============================================================

// Register setting
 #define	ADD_SYS_CON				0x01					// SReg Register Addresses
 #define	ADD_SBC_CON				0x02
 #define	ADD_DEC_CHAP			0x03
 #define	ADD_VOL_CON				0x04
 #define	ADD_AUDIO_CON			0x05
 #define	ADD_LED_CON				0x07
 #define	ADD_SBC_DATA			0x0A
 #define	ADD_INDEX_CHAP			0x0B
 #define	ADD_MAN_ID				0x11
 #define	ADD_Mem_TYP				0x12
 #define	ADD_Mem_CAPA			0x13
 #define	ADD_Total_CHAP_Num		0x14
 #define	ADD_SF_CRC				0x15
 #define	ADD_CRC_Result			0x16

 #define	CSB			//0x04	// PB2
 #define	CSBn		//0xFB
 #define	CSB_SEL		//0x02	// PB1
 #define	CSB_SELn	//0xFD


//===============================================================
// PC interface
//===============================================================

#define CMD_PRODUCT_SIZE 	33
#define CMD_DEVICE_SIZE 	24
#define CMD_RES_SIZE		1

#define STX_CODE1	0x16
#define STX_CODE2	0x16
#define ETX_CODE	0x03

#define REQ_LINK 		0x3C
#define RES_LINK		0x3E
#define CMD_MEM_SEL		0x30
#define CMD_MEM_WRITE	0x50
#define CMD_FINISH		0x60
#define RES_ACK			0xA0

#define ACK_ERR_NORMAL		0x00
#define ACK_CMD_ERR			0x01
#define ACK_CODE_ERR		0x02
#define ACK_PACKET_ERR		0x03

#define CMD_PRODUCT_INFO	0x10
#define CMD_DEVICE_INFO		0x12
//   0    1   2   3    4  - - -    n-1       n
// stx1 stx2 len cmd data - - - check_sum exit_code
//          len = n-5
