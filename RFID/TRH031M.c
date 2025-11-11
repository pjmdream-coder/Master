/*
********************************************************************************
* 3ALogics Inc.
* 7th Floor, Hyundai-office Bldg., 9-4, Sunae-dong. Bundang-gu, Seongnam-si,
* Gyeonggi-do, 463-783, Korea
*
* (c) Copyright 2007, 3ALogics, Korea
*
* Hardware : RSK-300
* Filename : TRH033M.c
* Version  : 1.0
* Programmer(s): Suk-Byoung Chea
* Created : 2007/12/10
* Description : 
********************************************************************************
*/
#include "common.h"
extern unsigned char   INTER_SEL;

void Write(unsigned char  Command, unsigned char  Address);


void SM_Inter(void)
{
#if 0
	RST	= 1;
	CSB	= 0;
	WRB	= 1;
	RDB	= 1;
	PALE	= 0;
	ADDR2	= 0;
	ADDR1	= 1;
	ADDR0	= 1;
	RST	= 0;
	Delay(t_500us);
	Write(REG_COMMAND, IDLE);
	#endif
	
}

void SPI_Inter(void)
{
#if 0
	RST	= 1;
	CSB	= 0;
	WRB	= 1;
	RDB	= 1;
	NSS	= 1;
	SCK	= 0;
	ADDR1	= 0;
	MOSI	= 0;
	ADBus	= 0xC2;
	MISO    = 0;
	RST	= 0;
	Delay(t_500us);
	Write(REG_COMMAND, IDLE);
	
#endif
    SET_NSS;
	SET_RST;
	Delay(t_500us);
	CLR_RST;
	Delay(t_500us);

	SPI_Write(REG_COMMAND, IDLE);
	
}

void SM_Write(unsigned char  Address, unsigned char  Command)
{
#if 0
	ADBus = Address;
	PALE = 1;
	PALE = 0;
	ADBus = Command;
	WRB = 0;
	WRB = 1;
	#endif
	
}

unsigned char  SM_Read(unsigned char  Address)
{
	unsigned char  temp;
#if 0


	ADBus = Address;
	PALE = 1;
	PALE = 0;

	ADBus = 0xFF;
	RDB = 0;
	temp = ADBus;
	RDB = 1;

	
#endif
	return temp;
}
/*
void SPI_Write( unsigned char  Address,  register unsigned char  Command)
{
	unsigned char  i;
	Address = 0x7F & (Address<<1);//?why shift address 1 bit?

	//NSS = 0;
	CLR_NSS;	
	for(i=0;i<8;i++)
	{
		if(Address & 0x80){
		                    SET_MOSI;//MOSI = 1;
		                    Delay(1);
		                    }
		else {
		      CLR_MOSI;//MOSI = 0;
		       Delay(5);
		      }
		//SCK = 1;
		SET_SCK;
		 Delay(1);
		//SCK = 0;
		CLR_SCK;
		 Delay(1);
		Address <<= 1;
	 }
	Delay(2);

	 for(i= 0; i<8; i++)
	 {
	 	if(Command & 0x80){
	 	                   SET_MOSI;//MOSI = 1;
	 	                    Delay(1);
	 	                   }
		else {
		                  CLR_MOSI;//MOSI = 0;
		                   Delay(1);
		                  }
		//SCK = 1;
		SET_SCK;
		 Delay(1);
		//SCK = 0;
		CLR_SCK;
		 Delay(1);
		Command <<= 1;
	 }
	 //NSS = 1;
	 SET_NSS;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                   
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               
}
*/
/*
unsigned char  SPI_Read(unsigned char  Address)
{
	unsigned char  i, temp=0x00;

	Address = 0x80 | (Address <<1);

	CLR_NSS//NSS = 0;
	for(i=0;i<8;i++)
	{
		if(Address & 0x80){
		                 SET_MOSI;//MOSI = 1;
		                  Delay(1);
		                 }
		else {
		                  CLR_MOSI;// MOSI = 0;
		                   Delay(1);
		                  }
		SET_SCK;//SCK = 1;
		 Delay(1);
		CLR_SCK;//SCK = 0;
		 Delay(1);
		Address <<= 1;
	}
	for(i= 0; i<8; i++)
	{
		SET_SCK;//SCK = 1;
		 Delay(1);
		//if(MISO) temp |= 0x01;
		if(CHK_MISO) temp |= 0x01;
		if(i != 7) temp <<= 1;
		CLR_SCK;//SCK = 0;
		 Delay(1);
	}
	SET_NSS;//NSS = 1;

	return temp;
}
*/
void TRH031M_INIT(void)
{
		SPI_Inter();
	//	SM_Write(0x3F, 0xA5);
	  //  SM_Write(0x01, 0x00);
	SPI_Write(0x01, 0x00);
		#if 0

	switch(INTER_SEL)
	{
		case Par_inter:	SM_Inter(); break;
		case ser_inter:	SPI_Inter(); break;
		default: SM_Inter(); break;
	}
	#endif
}

void Write(unsigned char  Address, unsigned char Command )
{
	SPI_Write(Address,Command );
#if 0
	switch(INTER_SEL)
	{
		case Par_inter:	SM_Write(Command, Address); break;
		case ser_inter:	SPI_Write(Command, Address); break;
		default: SM_Write(Command, Address); break;
	}
	#endif
	
}

unsigned char  Read(unsigned char  Address)
{

	unsigned char  temp;
		temp = SPI_Read(Address);
		#if 0
	switch(INTER_SEL)
	{
		case Par_inter:	temp = SM_Read(Address); break;
		case ser_inter:	temp = SPI_Read(Address); break;
		default: temp = SM_Read(Address); break;
	}
	#endif
	
	return temp;

	
}
/*
TRANSFER(unsigned char  DATA)
{
U8 TT;
TT=DATA;
}

void TRH_WRITE( unsigned char ADDRESS,  unsigned char DATA)
{
	TRANSFER(ADDRESS);
	TRANSFER(DATA);

	
}
*/
void SPI_Write_addr( unsigned char  Address)
{
	unsigned char  i;
	Address = 0x7F & (Address<<1);//?why shift address 1 bit?

	//NSS = 0;
	CLR_NSS;	
	for(i=0;i<8;i++)
	{
		if(Address & 0x80){
		                    SET_MOSI;//MOSI = 1;
		                    Delay(1);
		                    }
		else {
		      CLR_MOSI;//MOSI = 0;
		       Delay(5);
		      }
		//SCK = 1;
		SET_SCK;
		 Delay(1);
		//SCK = 0;
		CLR_SCK;
		 Delay(1);
		Address <<= 1;
	 }

	                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               
}

void SPI_Write_data( unsigned char  data)
{
	unsigned char  i;

	CLR_NSS;	
	for(i=0;i<8;i++)
	
	Delay(2);

	 for(i= 0; i<8; i++)
	 {
	 	if(data & 0x80){
	 	                   SET_MOSI;//MOSI = 1;
	 	                    Delay(1);
	 	                   }
		else {
		                  CLR_MOSI;//MOSI = 0;
		                   Delay(1);
		                  }
		//SCK = 1;
		SET_SCK;
		 Delay(1);
		//SCK = 0;
		CLR_SCK;
		 Delay(1);
		data <<= 1;
	 }
	 //NSS = 1;
	 SET_NSS;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                   
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               
}







