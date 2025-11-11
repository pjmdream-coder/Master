/*
********************************************************************************
* 3ALogics Inc.
* 7th Floor, Hyundai-office Bldg., 9-4, Sunae-dong. Bundang-gu, Seongnam-si,
* Gyeonggi-do, 463-783, Korea
*
* (c) Copyright 2007, 3ALogics, Korea
*
* Hardware : RSK-300
* Filename : Tag_it.c
* Version  : 1.0
* Programmer(s): Suk-Byoung Chea
* Created : 2007/12/10
* Description : 
********************************************************************************
*/
#include "common.h"
extern unsigned char   ERROR;
extern unsigned char   RxCom;
extern unsigned char   RxLen;
extern unsigned char   RxPRO;

 unsigned char   TCID[10];


extern unsigned char   com_loop;
extern unsigned char   Len;

void SPI_Write_3( unsigned char  Address,  register unsigned char  Command)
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
	//Dprintf("#command-> %x\n\r",Command);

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

unsigned char  SPI_Read_3(unsigned char  Address)
{
	unsigned char  i, temp=0x00;

	Address = 0x80 | (Address <<1);

	CLR_NSS//NSS = 0;
	for(i=0;i<8;i++)
	{
		if(Address & 0x80){
		                 SET_MOSI;//MOSI = 1;
		                 //TxString0(" 1");
		                  //Delay(1);
		                 }
		else {
		                  CLR_MOSI;// MOSI = 0;
						   
		                  //TxString0(" 0");
		                  // Delay(1);
		                  }
		SET_SCK;//SCK = 1;
		 Delay(1);
		CLR_SCK;//SCK = 0;
		 Delay(1);
		Address <<= 1;
	}
	 //TxString0("\n\r");
	 
		  DEV_WaitMS(5);
	for(i= 0; i<8; i++)
	{
		SET_SCK;//SCK = 1;
		 Delay(10);
		//if(MISO) temp |= 0x01;
		if(CHK_MISO){
			temp |= 0x01;
			//TxString0(" 1");
			}
		if(i != 7) temp <<= 1;
		CLR_SCK;//SCK = 0;
		 Delay(1);
	}
	SET_NSS;//NSS = 1;
	DEV_WaitMS(5);
	//TxString0("\n\r");

	//Dprintf("#return-> %x\n\r",temp);

	return temp;
}

void Tagit_REG(void)
{	
	//Analog Setting
	SPI_Write_3(REG_TXCONTROL, MS1 | F100ASK | TX2Inv | TX2RFEN | TX1RFEN);
	SPI_Write_3(REG_CWCONDUCTANCE, CwCon1R);
	SPI_Write_3(REG_RXCONTROL1, VGAGain18);
	SPI_Write_3(REG_RXTHRESHOLD, HYR180mv);
	
	//Digital Setting
	SPI_Write_3(REG_CODCONTROL, Tag_it_TxCoding);
	SPI_Write_3(REG_DECODCONTROL, Tag_it_DeCoding);
	SPI_Write_3(REG_REDUNDANCY, RxCRCE | TxCRCEn | ParityOdd| ParityEn);
	SPI_Write_3(REG_RXWAIT, 0x06);

	if((RxPRO == PRO_TAGIT)  &&  (RxCom == COM_TAGIT_REG)) PUT_STRING("Tag-it Register Setting\n");
}

void TAGIT_GET_BLOCK(unsigned char  *PARAM)
{
	unsigned char  i;
	
	SPI_Write_3(REG_CONTROL, FlushFIFO);
	for(i=0; i<RxLen; i++) SPI_Write_3(REG_FIFODATA, PARAM[i]);
	
	SPI_Write_3(REG_COMMAND, TRANSCEIVE);

	Delay(t_10ms);

	
	Len = SPI_Read_3(REG_FIFOLENGTH);
	ERROR = SPI_Read_3(REG_ERRFLAG);
	SPI_Write_3(REG_COMMAND, IDLE);
	SPI_Write_3(0x2E, 0x00);

	if((Len != 0) && !(ERROR&ERRFLAG_CRCErr))
	{
		PUT_STRING("Tag-it Geg_Block Response = ");
		for(i=0; i<Len; i++) UART_HEX2ASCII(SPI_Read_3(REG_FIFODATA));
		PUT_STRING("\n");
	}
	else 
	{
		PUT_STRING("Tag-it Geg_Block NO Response\n");
	}
	SPI_Write_3(REG_COMMAND, IDLE);
}


void TAGIT_GET_VERSION(unsigned char  *PARAM)
{
	unsigned char  i;
	unsigned char  Check = 0x00;
	
	SPI_Write_3(REG_CONTROL, FlushFIFO);
	for(i=0; i<RxLen; i++) SPI_Write_3(REG_FIFODATA, PARAM[i]);
	
	SPI_Write_3(REG_COMMAND, TRANSCEIVE);

	Delay(t_10ms);

	
	Len = SPI_Read_3(REG_FIFOLENGTH);
	ERROR = SPI_Read_3(REG_ERRFLAG);
	SPI_Write_3(REG_COMMAND, IDLE);
	SPI_Write_3(0x2E, 0x00);

	if((Len != 0) && !(ERROR&ERRFLAG_CRCErr))
	{
		for(i=0; i<Len; i++) TCID[i] = SPI_Read_3(REG_FIFODATA);
		for(i=0; i<Len; i++) Check += TCID[i];
		if((Check != 0) && (TCID[0] == 0x03))
		{
			PUT_STRING("Tag-it Get_Version Response = ");
			PUT_STRING("%");
			for(i=0; i<Len; i++){ UART_HEX2ASCII(TCID[i]); PUT_STRING(" ");}
			PUT_STRING("\n");
			//LCD_TagIt_DISPlay();
		}
	}
	else 
	{
		PUT_STRING("Tag-it Get_Version NO Response\n");
	}
	SPI_Write_3(REG_COMMAND, IDLE);
}

void TAGIT_PUT_BLOCK(unsigned char  *PARAM)
{
	unsigned char  i;
	
	SPI_Write_3(REG_CONTROL, FlushFIFO);
	for(i=0; i<RxLen; i++) SPI_Write_3(REG_FIFODATA, PARAM[i]);
	
	SPI_Write_3(REG_COMMAND, TRANSCEIVE);

	Delay(t_10ms);

	
	Len = SPI_Read_3(REG_FIFOLENGTH);
	ERROR = SPI_Read_3(REG_ERRFLAG);
	SPI_Write_3(REG_COMMAND, IDLE);
	SPI_Write_3(0x2E, 0x00);

	if((Len != 0) && !(ERROR&ERRFLAG_CRCErr))
	{
		PUT_STRING("Tag-ti Put_Block Response = ");
		for(i=0; i<Len; i++) UART_HEX2ASCII(SPI_Read_3(REG_FIFODATA));
		PUT_STRING("\n");
	}
	else 
	{
		PUT_STRING("Tag-it Put_Block NO Response\n");
	}
	SPI_Write_3(REG_COMMAND, IDLE);
}

			
void TAGIT_PUT_BLOCK_LOCK(unsigned char  *PARAM)
{
	unsigned char  i;
	
	SPI_Write_3(REG_CONTROL, FlushFIFO);
	for(i=0; i<RxLen; i++) SPI_Write_3(REG_FIFODATA, PARAM[i]);
	
	SPI_Write_3(REG_COMMAND, TRANSCEIVE);

	Delay(t_10ms);

	
	Len = SPI_Read_3(REG_FIFOLENGTH);
	ERROR = SPI_Read_3(REG_ERRFLAG);
	SPI_Write_3(REG_COMMAND, IDLE);
	SPI_Write_3(0x2E, 0x00);

	if((Len != 0) && !(ERROR&ERRFLAG_CRCErr))
	{
		PUT_STRING("Tag-ti Put_Block_Lock Response = ");
		for(i=0; i<Len; i++) UART_HEX2ASCII(SPI_Read_3(REG_FIFODATA));
		PUT_STRING("\n");
	}
	else 
	{
		PUT_STRING("Tag-it Put_Block_Lock NO Response\n");
	}
	SPI_Write_3(REG_COMMAND, IDLE);
}

void TAGIT_LOCK_BLOCK(unsigned char  *PARAM)
{
	unsigned char  i;
	
	SPI_Write_3(REG_CONTROL, FlushFIFO);
	for(i=0; i<RxLen; i++) SPI_Write_3(REG_FIFODATA, PARAM[i]);
	
	SPI_Write_3(REG_COMMAND, TRANSCEIVE);

	Delay(t_10ms);

	
	Len = SPI_Read_3(REG_FIFOLENGTH);
	ERROR = SPI_Read_3(REG_ERRFLAG);
	SPI_Write_3(REG_COMMAND, IDLE);
	SPI_Write_3(0x2E, 0x00);

	if((Len != 0) && !(ERROR&ERRFLAG_CRCErr))
	{
		PUT_STRING("Tag-ti Lock_Block Response = ");
		for(i=0; i<Len; i++) UART_HEX2ASCII(SPI_Read_3(REG_FIFODATA));
		PUT_STRING("\n");

	}
	else 
	{
		PUT_STRING("Tag-it Lock_Block NO Response\n");
	}
	SPI_Write_3(REG_COMMAND, IDLE);
}
			



void TAGIT_UID(void)
{
	unsigned char  i;
	unsigned char  Check = 0x00;
	
	SPI_Write_3(REG_CONTROL, FlushFIFO);
	SPI_Write_3(REG_FIFODATA, COM_TAGIT_GET_VERSION);
	
	SPI_Write_3(REG_COMMAND, TRANSCEIVE);

	Delay(t_10ms);

	
	Len = SPI_Read_3(REG_FIFOLENGTH);
	ERROR = SPI_Read_3(REG_ERRFLAG);
	SPI_Write_3(REG_COMMAND, IDLE);
	SPI_Write_3(0x2E, 0x00);

	if((Len == 9) && !(ERROR&ERRFLAG_CRCErr))
	{
		for(i=0; i<Len; i++) TCID[i] = SPI_Read_3(REG_FIFODATA);
		for(i=0; i<Len; i++) Check += TCID[i];
		if((Check != 0) && (TCID[0] == 0x03))
		{
			PUT_STRING("Tag-it UID = ");
			PUT_STRING("%");
			for(i=0; i<Len; i++){ UART_HEX2ASCII(TCID[i]); PUT_STRING(" ");}
			PUT_STRING("\n");
			//LCD_TagIt_DISPlay();
		}
		
	}
	SPI_Write_3(REG_COMMAND, IDLE);
}

void TAGIT(void)
{
	Tagit_REG();
	TAGIT_UID();
}

void TAGIT_LOOP(void)
{
	while(com_loop)
	{
		TAGIT();
	}
}
	
