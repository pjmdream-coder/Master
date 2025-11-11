//****************************************
//   PROJECT NAME :  USB Controller
//   PROJECT CODE :  
//
//   PART NAME    :  Main.c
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


#include  "..\deviceIO.h"
#include  "Voice_FC10X.h"
#include  "..\Pin_MAP.h"


//=======================================================================================================================
//*********************************************//
//*****  System Register & Parameter Set  *****//
//*********************************************//
//----------------------------------------
//--------  SYS Control Reg. Define

#define FOSC 8000000// Clock Speed
#define BAUD 115200
#define MYUBRR FOSC/16/BAUD-1

//=======================================================================================================================
//*********************************************//
//*****    System Common Function Set     *****//
//*********************************************//

void IO_Port_init(void);
void SPI_MasterInit(void);
extern void Timer0_Init(void);
U8 GetKey(void);

extern void SPI_MasterTransmit(char);
extern U8 SPI_MasterReceive(void);

extern void Register_Write(U8, U8);
extern U8 Register_Read(U8);

//=======================================================================================================================
//*********************************************//
//*****       System Main Routine         *****//
//*********************************************//
void voice_main(void)
{
  volatile U8 res;
  //U8 Rdata;
  //U8 i=0;
  SPI_MasterInit();			    // SPI intialize
  DEV_WaitMS(200);

  Register_Write(ADD00_LED_CON, 0x00);    // LED off
  Register_Write(ADD00_AUDIO_CON, 0x02);  // stop
  Register_Write(ADD00_SYS_CON, 0x08);    // read_id 
  Register_Write(0x04, 0x12);
  
  /*
  while(1)
  {
    Register_Write(ADD00_DEC_CHAP, i);	// 1'st phrase Play
    DEV_WaitMS(100);
    do { Rdata = Register_Read(ADD00_SBC_CON); }	// SBC flag check
    while ((Rdata&0x80));	// SBCon check
    DEV_WaitMS(20000);
    i++;
    if(i>20)break;
  }	
  */
}

void voice_set(unsigned int voice_mag)
{
  SPI_MasterInit();			    // SPI intialize
  DEV_WaitMS(200);

  Register_Write(ADD00_LED_CON, 0x00);    // LED off
  Register_Write(ADD00_AUDIO_CON, 0x02);  // stop
  Register_Write(ADD00_SYS_CON, 0x08);    // read_id 
  Register_Write(0x04, voice_mag);
  
}

void voice_play(int i)
{
  #if 1
    Register_Write(ADD00_DEC_CHAP, i);	
  #endif
}

//===================================================================
//*********************************************//
//*****       System Initialization       *****//
//*********************************************//
#if 0
void IO_Port_init(void)
{
    // Port Init
	/* Define pull-ups and set outputs high */
	/* Define directions for port pins */
	

	// PORTA는 bidirection
	PORTA = 0x00;	//PA0~7
	DDRA = 0x00;	//input
	
	// 7  6  5   4     3       2         1        0
	//SCK,SO,SI,CSB,CSB_SF,USB_RESETB,USB_TXEB,USB_RXFB
	// O   I  O  O     O       O         I        I
	PORTB = (1<<PB7)|(1<<PB6)|(1<<PB5)|(1<<PB4)|(1<<PB3)|(1<<PB2);	// SCK=1,SO=pullup,SI=1,CSB=1,CSB_SF=1,CSB_RESETB=1
	DDRB = (1<<DDB7)|(1<<DDB5)|(1<<DDB4)|(1<<DDB3)|(1<<DDB2);
	
	//    7         6       5    4   3    2    1    0
	//USB_PWRENB,USB_RDB,USB_WR,XX,LED3,LED2,LED1,LED0
	//    I         O       O    I   O    O    O    O
	PORTC = (1<<PB6);							//USB_RDB=1,USB_WR=0,PC0~3 low
	DDRC = (1<<DDC6)|(1<<DDC5)|(1<<DDC3)|(1<<DDC2)|(1<<DDC1)|(1<<DDC0);
	
	//   7        6      5  4     3      2     1     0
	//KEY_play,KEY_stop,XX,XX,MODE_sel,BUSY,CSB_SEL,MCU
	//   I        I      I  I     I      I,    O,    O
	PORTD = (1<<PD7)|(1<<PD6)|(1<<PD0); // PD7~6 pull up, CSB_SEL=0,MCU=1
	DDRD = (1<<DDD1)|(1<<DDD0);
}
#endif

void SPI_MasterInit(void)
{
#ifdef using_SPI
//	DDR_SPI = (1<<DD_MOSI)|(1<<DD_SCK);
	/* Enable SPI, Master, spi mode3, set clock rate fck/16 */
	SPCR = (1<<SPE)|(1<<MSTR)|(1<<CPOL)|(1<<CPHA)|(1<<SPR0);
	/* Enable SPI, Master, spi mode3, set clock rate fck/2 */
//	SPCR = (1<<SPE)|(1<<MSTR)|(1<<CPOL)|(1<<CPHA);
//	SPSR = (1<<SPI2X); // 2x
#endif
}



U8 OldKey;
U8 GetKey(void)
{
	U8 NewKey, PushKey; //, PullKey;
	U8 ReturnVal;
	NewKey = ~PIND;								// 현재의 키값
 	PushKey = ((OldKey ^ NewKey) & NewKey);		// Push 순간만 체크한다
//	PullKey = ((OldKey ^ NewKey) & OldKey);		// Pull 순간만 체크한다
	OldKey = NewKey;

	if (!PushKey) 		// 아무키도 안눌렸음.
		ReturnVal = 0x0;
	else if (PushKey&0x40) 		// 1st key
		ReturnVal = 1;
	else if (PushKey&0x80) 		// 2nd key
		ReturnVal = 2;
	else 				 		// Error
		ReturnVal = 0xff;

	return ReturnVal;
}
