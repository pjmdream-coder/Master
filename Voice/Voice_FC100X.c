//****************************************
//   PROJECT NAME :  FC100X downloader
//   PROJECT CODE :  
//
//   PART NAME    :  FC100X.c
//   VERSION      :  V 1.00.00A
//
//   START   DATE :  
//   END     DATE :  
//
//   COTROLLER    :  ATmega8 [ATMEL]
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



//*****************************************//
//----   Standard Function Include    -----//

//#include  <avr/io.h>               // ATmega I/O register definitions  <WinAVR>
//#include  <avr/interrupt.h>
#include  "..\deviceIO.h"
#include  "..\Pin_MAP.h"
#include  "Voice_FC10X.h"



//		16M x'tal  U2X=1      U2X=0
#define	baud115200	16		//8	
#define	baud57600	34		//16
#define	baud38400	51		//25
#define	baud19200	103		//51
#define	baud9600	207		//103
//		16M x'tal

//void Sleep10m(U8);
void SPI_MasterTransmit(U8);
U8 SPI_MasterReceive(void);
U8	 USART_Receive(void);
void USART_Transmit( U8 );
void USART_Init (U16);

// for FC100X
void Register_Write(U8, U8);
U8 Register_Read(U8);

//===================================================================
//*********************************************//
//*****        SPI                        *****//
//*********************************************//
#ifdef using_SPI
void SPI_MasterTransmit(U8 cData)
{
	/* Start transmission */
	SPDR = cData;
	/* Wait for transmission complete */
	while(!(SPSR & (1<<SPIF)));
}

U8 SPI_MasterReceive(void)
{
	/* Wait for Receive complete */
	SPDR = 0x00;	//dummy
	while(!(SPSR & (1<<SPIF)));
	return SPDR;
}
#else

#define      Voice_cs_low                     PORTB_Bit0=0;
#define      Voice_cs_high                    PORTB_Bit0=1;

#define      Voice_sck_low                    PORTB_Bit1=0;
#define      Voice_sck_high                    PORTB_Bit1=1;

#define      Voice_fdi_low                    PORTB_Bit2=0
#define      Voice_fdi_high                    PORTB_Bit2=1


#define      Voice_fdo_low                    PORTB_Bit3=0
#define      Voice_fdo_high                    PORTB_Bit3=1


void SPI_MasterTransmit(U8 cData)
{
	U8 i;
	U8 dat;		
	for(i=0,dat=cData; i<8; i++) {				// Address (8-bit)
	//	PORTB &= ~SCK;	// SCLK = 0
      Voice_sck_low;    
	//(dat&0x80)? (PORTB |= SDATI):      (PORTB &= ~SDATI);
	    (dat&0x80)? (Voice_fdi_high) : (Voice_fdi_low);  
		dat <<= 1;
		//Delay(1);
		//PORTB |= SCK;	// SCLK = 1
		 Voice_sck_high   
		// Delay(1);
	}
	Delay(1);
}

U8 SPI_MasterReceive(void)
{
	U8 i;
	U8 indata;
	
	for(i=0,indata=0; i<8; i++) {				// Data_In (8-bit)
		//PORTB &= ~SCK;	// SCLK = 0
		 Voice_sck_low  
		//PORTB |= SCK;	// SCLK = 1
		//Delay(1);
		asm("nop");
		//nop();
		Voice_sck_high  
		indata <<= 1;
		if (PINB&SDATO)	indata |= 0x01;
		else			indata &= ~0x01;
	}
	//Delay(10);
	return (U8)indata;
}
#endif


//===================================================================
//*********************************************//
//*****        USART                      *****//
//*********************************************//
#if 0
void USART_Init( U16 ubrr)
{
	/* Set baud rate */
	UBRRH = (U8)(ubrr>>8);
	UBRRL = (U8)ubrr;
	/* U2X=1 */
	UCSRA = (1<<U2X);
	/* Enable receiver and transmitter */
	UCSRB = (1<<RXEN)|(1<<TXEN);
	/* Set frame format: 8data, 2stop bit */
	//UCSRC = (1<<URSEL)|(1<<USBS)|(3<<UCSZ0);
	/* Set frame format: 8data, 1stop bit */
	UCSRC = (1<<URSEL)|(0<<USBS)|(3<<UCSZ0);
}

U8 USART_Receive( void )
{
	/* Wait for data to be received */
	while ( !(UCSRA & (1<<RXC)) )
	;
	/* Get and return received data from buffer */
	return UDR;
}

void USART_Transmit( U8 data )
{
	/* Wait for empty transmit buffer */
	while ( !( UCSRA & (1<<UDRE)) )
	;
	/* Put data into buffer, sends the data */
	UDR = data;
}
#endif

//===================================================================
//*********************************************//
//*****        FC100x                     *****//
//*********************************************//

void Register_Write(U8 addr, U8 outdat)
{	
	//PORTB &= ~CSB;		//CSB = 0
	Voice_cs_low

	SPI_MasterTransmit(addr);
	SPI_MasterTransmit(outdat);

	//
	Voice_cs_high
	//PORTB |= CSB;		//CSB = 1
}

#if 0
U8 Register_Read(U8 addr)
{
	U8 indata, Rdata0, Rdata1;
	
	//PORTB &= ~CSB;	//CSB = 0
	Voice_cs_low
	SPI_MasterTransmit(ADD20_Voice_Version_H|0x80);
	Rdata0 = SPI_MasterReceive();
	//Voice_cs_high
	//PORTB |= CSB;	//CSB = 1
	
	//PORTB &= ~CSB;	//CSB = 0
	//Voice_cs_low
	SPI_MasterTransmit(ADD20_Voice_Version_L|0x80);
	Rdata1 = SPI_MasterReceive();
	Voice_cs_high
	//PORTB |= CSB;	//CSB = 1
	
	if ((Rdata0==0x10) && (Rdata0==0x21)) { // fc102x
		//PORTB &= ~CSB;	//CSB = 0
		//Voice_cs_low
		SPI_MasterTransmit(addr|0x80);
		indata = SPI_MasterReceive();
		//Voice_cs_high
		//PORTB |= CSB;	//CSB = 1
	}
	else {									 // fc100x
		//PORTB &= ~CSB;	//CSB = 0
		//Voice_cs_low
		SPI_MasterTransmit(addr|0x40);
		indata = SPI_MasterReceive();
		//Voice_cs_high
		//PORTB |= CSB;	//CSB = 1
	}
	Voice_cs_high

	return (U8)indata;
}
#else
U8 Register_Read(U8 addr)
{
	U8  indata;
		Voice_cs_low
	SPI_MasterTransmit(addr|0x40);

   indata = SPI_MasterReceive();
		Voice_cs_high
		//PORTB |= CSB;	//CSB = 1


	return (U8)indata;
}

#endif


//===================================================================
//*********************************************//
//*****        extra                      *****//
//*********************************************//
#if 0
void Sleep10m(U8 delay)
{
  U8 i,j,k;

       for(k=0;k<delay;k++)
       {
         for (i= 0;i<64;i++)
         {
			 for (j=0;j<250;j++)
			 {
			  asm("nop");
			  
			  }
		 }
      }
  
}
#endif
