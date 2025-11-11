/*
********************************************************************************
* 3ALogics Inc.
* 7th Floor, Hyundai-office Bldg., 9-4, Sunae-dong. Bundang-gu, Seongnam-si,
* Gyeonggi-do, 463-783, Korea
*
* (c) Copyright 2007, 3ALogics, Korea
*
* Hardware : RSK-300
* Filename : ISO14443B.c
* Version  : 1.0
* Programmer(s): Suk-Byoung Chea
* Created : 2007/12/10
* Description : 
********************************************************************************
*/

#include "common.h"

 unsigned char   BCID[12];
 unsigned char   BDATA[20];
extern unsigned char   RxCom;
 	extern unsigned char   RxPRO;

	extern unsigned char   ERROR;
	extern unsigned char   com_loop;
		extern unsigned char   Len;

		
		void SPI_Write_2( unsigned char  Address,  register unsigned char  Command)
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
		
		unsigned char  SPI_Read_2(unsigned char  Address)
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
void ISO14443B_REG(void)
{
	//Analog Setting
	
	//Dprintf("ISO14443B_REG\n\r");
	SPI_Write_2(REG_TXCONTROL, MS1 | TX2Inv | TX2RFEN | TX1RFEN);
	SPI_Write_2(REG_CWCONDUCTANCE, CwCon1R);
	SPI_Write_2(REG_MODCONDUCTANCE, ModCon9R);
	//SPI_Write_2(REG_RXCONTROL1, VGAGain18);
	SPI_Write_2(REG_RXCONTROL1, 0x01);
	SPI_Write_2(REG_RXTHRESHOLD, HYR180mv);
	
	//Digital Setting
	SPI_Write_2(REG_CODCONTROL, ISO14443B_TxCoding);
	SPI_Write_2(REG_DECODCONTROL, ISO14443B_DeCoding);
	SPI_Write_2(REG_BFRAMMING, EOFWidth | CharSpacing0 | SOFWidth1 | SOFWidth0);
	
	SPI_Write_2(REG_RXWAIT, 0x06);
	
	SPI_Write_2(REG_REDUNDANCY, CRCB | RxCRCE | TxCRCEn);

	if((RxPRO == PRO_ISO14443B)  &&  (RxCom == COM_ISO14443B_REG)) PUT_STRING("ISO14443B Register Setting\n");

}
extern U8 iso14443B_buf_full_flag;

unsigned char  ISO14443B_REQB(unsigned char  Commad)
{
	unsigned char  i;
	unsigned char  Check = 0x00;
	
	//Dprintf("ISO14443B_REQB\n\r");
	SPI_Write_2(REG_CONTROL, FlushFIFO);
	SPI_Write_2(REG_FIFODATA, 0x05);
	SPI_Write_2(REG_FIFODATA, 0x00);
	SPI_Write_2(REG_FIFODATA, Commad);
	SPI_Write_2(REG_COMMAND, TRANSCEIVE);
	
	Delay(t_10ms);
	
	Len = SPI_Read_2(REG_FIFOLENGTH);
	ERROR = SPI_Read_2(REG_ERRFLAG);
	SPI_Write_2(REG_COMMAND, IDLE);
	SPI_Write_2(0x2E, 0x00);
	
	if((Len == 12) && !(ERROR&ERRFLAG_CRCErr))
	{
		for(i = 0; i<Len; i++) BCID[i] = SPI_Read_2(REG_FIFODATA);
		SPI_Write_2(REG_COMMAND, IDLE);
		
		for(i=0; i<Len; i++) Check += BCID[i];

		if((Check != 0x00) && (BCID[0] == 0x50))
		{
			if(((RxPRO == PRO_ISO14443B)  &&  (RxCom == COM_ISO14443B_REQB)) || ((RxPRO == PRO_ISO14443B)  &&  (RxCom == COM_ISO14443B_WUPB))) 
			{
				Dprintf("ISO14443B ATQB = ");
				for(i=0; i<Len; i++) {
										UART_HEX2ASCII(BCID[i]);
										Dprintf(" %x",BCID[i]);
					}
				PUT_STRING("\n");
			}
			else
			{
			iso14443B_buf_full_flag=1;
				//Dprintf("ISO14443B UID = ");
				//PUT_STRING("%");
				//for(i=0; i<Len; i++){ UART_HEX2ASCII(BCID[i]);  Dprintf(" %x",BCID[i]);PUT_STRING(" ");}
				//PUT_STRING("\n");
				//LCD_ISO14443B_DISPlay();
			}
			return RESPONSE_OK;
		}
		else return RESPONSE_FAIL;	
	}
	else
	{
		SPI_Write_2(REG_COMMAND, IDLE);
		if((RxPRO == PRO_ISO14443B)  &&  (RxCom == COM_ISO14443B_REQB)) PUT_STRING("ISO14443B NO Card\n");
		if((RxPRO == PRO_ISO14443B)  &&  (RxCom == COM_ISO14443B_WUPB)) PUT_STRING("ISO14443B NO Card\n");
	}
}

unsigned char  ISO14443B_ATTRIB(unsigned char  Command)
{
	unsigned char  i;
	//Dprintf("ISO14443B_ATTRIB\n\r");

	SPI_Write_2(REG_CONTROL, FlushFIFO);
	SPI_Write_2(REG_FIFODATA, Command);
	
	for(i=0; i<4; i++) SPI_Write_2(REG_FIFODATA, BCID[i+1]);

	SPI_Write_2(REG_FIFODATA, 0x00);		// Param 1
	SPI_Write_2(REG_FIFODATA, 0x00);		// Param 2
	SPI_Write_2(REG_FIFODATA, 0x01);		// Param 3
	SPI_Write_2(REG_FIFODATA, 0x07);		// CID

	SPI_Write_2(REG_COMMAND, TRANSCEIVE);

	Delay(t_10ms);
	
	Len = SPI_Read_2(REG_FIFOLENGTH);
	ERROR = SPI_Read_2(REG_ERRFLAG);
	SPI_Write_2(REG_COMMAND, IDLE);
	SPI_Write_2(0x2E, 0x00);

	if((Len != 0) && !(ERROR&ERRFLAG_CRCErr))
	{
		for(i = 0; i<Len; i++) BDATA[i] = SPI_Read_2(REG_FIFODATA);
		SPI_Write_2(REG_COMMAND, IDLE);
		if((RxPRO == PRO_ISO14443B)  &&  (RxCom == COM_ISO14443B_ATTRIB)) 
		{
			PUT_STRING("ISO14443B ATTRIB Response = ");
			for(i=0; i<Len; i++) UART_HEX2ASCII(BDATA[i]);
			PUT_STRING("\n");
		}	
		return RESPONSE_OK;
	}
	else
	{
		SPI_Write_2(REG_COMMAND, IDLE);
		if((RxPRO == PRO_ISO14443B)  &&  (RxCom == COM_ISO14443B_ATTRIB)) PUT_STRING("NO ISO14443B ATTRIB Response!!\n"); 
		return RESPONSE_FAIL;
	}
}


unsigned char  ISO14443B_HLTB(unsigned char  Command)
{
	unsigned char  i;
	//Dprintf("ISO14443B_HLTB\n\r");

	SPI_Write_2(REG_CONTROL, FlushFIFO);
	SPI_Write_2(REG_FIFODATA, Command);
	
	for(i=0; i<4; i++) SPI_Write_2(REG_FIFODATA, BCID[i+1]);

	SPI_Write_2(REG_COMMAND, TRANSCEIVE);

	Delay(t_10ms);
	
	Len = SPI_Read_2(REG_FIFOLENGTH);
	ERROR = SPI_Read_2(REG_ERRFLAG);
	SPI_Write_2(REG_COMMAND, IDLE);
	SPI_Write_2(0x2E, 0x00);

	if((Len != 0) && !(ERROR&ERRFLAG_CRCErr))
	{
		for(i = 0; i<Len; i++) BDATA[i] = SPI_Read_2(REG_FIFODATA);
		SPI_Write_2(REG_COMMAND, IDLE);
		if((RxPRO == PRO_ISO14443B)  &&  (RxCom == COM_ISO14443B_HLTA)) 
		{
			PUT_STRING("ISO14443B HLTB Response = ");
			for(i=0; i<Len; i++) UART_HEX2ASCII(BDATA[i]);
			PUT_STRING("\n");
		}

		return RESPONSE_OK;
	}
	else
	{
		SPI_Write_2(REG_COMMAND, IDLE);
		if((RxPRO == PRO_ISO14443B)  &&  (RxCom == COM_ISO14443B_HLTA))  PUT_STRING("NO ISO14443B HLTB Response!!\n"); 
		return RESPONSE_FAIL;
	}
}

void ISO14443B(void)
{
	//Dprintf("ISO14443B\n\r");

	ISO14443B_REG();
	ISO14443B_REQB(COM_ISO14443B_REQB);
}

void ISO14443B_LOOP(void)
{
	//Dprintf("ISO14443B_LOOP\n\r");

	while(com_loop)
	{
		ISO14443B();
	}
}
	


		
		
		
