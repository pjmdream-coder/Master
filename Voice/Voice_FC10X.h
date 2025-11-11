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
//   PROGRAMMER   :  
//
//
//   COTROLLER    :  ATmega8 [ATMEL]
//   CLOCK FREQ.  :  16.000 MHZ
//   Compiler     :  WinAVR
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
 #define	ADD00_SYS_CON				0x01
 #define	ADD00_SBC_CON				0x02
 #define	ADD00_DEC_CHAP				0x03
 #define	ADD00_VOL_CON				0x04
 #define	ADD00_AUDIO_CON				0x05
 #define	ADD00_LED_CON				0x07
 #define	ADD00_SBC_DATA				0x0A
 #define	ADD00_INDEX_CHAP			0x0B
 #define	ADD00_MAN_ID				0x11
 #define	ADD00_Mem_TYP				0x12
 #define	ADD00_Mem_CAPA				0x13
 #define	ADD00_Total_CHAP_Num		0x14
 #define	ADD00_SF_CRC				0x15
 #define	ADD00_CRC_Result			0x16
 
 
//===============================================================
// FC102X interface
//===============================================================

// Register setting
 #define	ADD20_SBC_MON				0x00
 #define	ADD20_SYS_CON				0x01
 #define	ADD20_DEC_CHAP_H			0x02
 #define	ADD20_DEC_CHAP_L			0x03
 #define	ADD20_Index_Chap_H			0x04
 #define	ADD20_Index_Chap_L			0x05
 #define	ADD20_SBC_DATA				0x06
 #define	ADD20_VOL_CON				0x07
 #define	ADD20_LED_CON				0x08
 #define	ADD20_Special_Func1 		0x09
 #define	ADD20_Repeat_NUM 			0x0A
 #define	ADD20_KEY_INDEX 			0x0B
 #define	ADD20_Remain_FIFO 			0x0C
 #define	ADD20_CRC_Result  			0x0D
 #define	ADD20_Total_Chap_H  		0x0E
 #define	ADD20_Total_Chap_L 			0x0F
 
 #define	ADD20_Voice_Version_H 		0x70
 #define	ADD20_Voice_Version_L 		0x71

void voice_main(void);
void voice_play(int i);
