//****************************************
//   PROJECT NAME :  USB Controller
//   PROJECT CODE :  
//
//   PART NAME    :  define.h
//   VERSION      :  V 1.00.00
//
//   START   DATE :  
//   END     DATE :  
//
//   COTROLLER    :  ATmega16A [ATMEL]
//   CLOCK FREQ.  :  8.000 MHZ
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

 #define	SCK			0x02//0x80	// PB7
 #define	SDATO		0x08//0x40	// PB6
 #define	SDATI		0x04//0x20	// PB5
 #define	CSB			0x01//0x10	// PB4
 
 #define	BUSY		0x04	// PD2
 #define	CSB_SEL		0x02	// PD1
 #define	MCU			0x01	// PD0



//===============================================================
// I/F board Serial Flash interface
//===============================================================

#define	SCK_SF		0x80	// PB7
#define	SO_SF		0x40	// PB6
#define	SI_SF		0x20	// PB5
 
#define	CSB_SF		0x08	// PB3
 
  
//===============================================================
// USB interface
//===============================================================

#define	USB_Dx		0xFF	// PA0~7
 
#define	USB_RESETB	0x04	// PB2
#define	USB_TXEB	0x02	// PB1
#define	USB_RXFB	0x01	// PB0
 
 
#define	USB_RDB		0x40	// PD6
#define	USB_WR		0x20	// PD5


//===============================================================
// Key & others interface
//===============================================================

#define	MODE_sel	0x08	// PD3

#define	KEY_STOP	0x80	// PD7
#define	KEY_PLAY	0x40	// PD6
 
 
#define	pLED_ERR2	0x08	// PC3
#define	pLED_ERR1	0x04	// PC2
#define	pLED_OK2	0x02	// PC1
#define	pLED_OK1	0x01	// PC0
