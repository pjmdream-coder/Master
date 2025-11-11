/*
********************************************************************************
* 3ALogics Inc.
* 7th Floor, Hyundai-office Bldg., 9-4, Sunae-dong. Bundang-gu, Seongnam-si,
* Gyeonggi-do, 463-783, Korea
*
* (c) Copyright 2007, 3ALogics, Korea
*
* Hardware : RSK-300
* Filename : ISO14443A.c
* Version  : 1.0
* Programmer(s): Suk-Byoung Chea
* Created : 2007/12/10
* Description : 
********************************************************************************
*/
#include "common.h"

    unsigned char   ATQA[2];
	unsigned char   ACID[5];
	unsigned char   ACID1[5];
	unsigned char   ACID2[5];
	unsigned char   ACID3[5];
	unsigned char   SAK;
	extern unsigned char   RxCom;

extern unsigned char    ERROR;
extern unsigned char   RxPRO;


extern unsigned char   com_loop;
extern unsigned char   Len;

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

unsigned char  SPI_Read(unsigned char  Address)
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


void ISO14443A_REG(void)
{
	//Dprintf("ISO14443A_REG\n\r");

	//Analog Setting
	SPI_Write(REG_TXCONTROL, MS1 | F100ASK | TX2Inv | TX2RFEN | TX1RFEN);
	SPI_Write(REG_CWCONDUCTANCE, CwCon1R);
	//SPI_Write(REG_RXCONTROL1, VGAGain18);
	SPI_Write(REG_RXCONTROL1, 0x01);
	SPI_Write(REG_RXTHRESHOLD, HYR180mv);
	
	//Digital Setting
	SPI_Write(REG_CODCONTROL, ISO14443A_TxCoding);
	SPI_Write(REG_DECODCONTROL, ISO14443A_DeCoding);
	
	SPI_Write(REG_RXCONTROL2, ADcdMd);
	SPI_Write(REG_RXWAIT, 0x06);

	if((RxPRO == PRO_ISO14443A)  &&  (RxCom == COM_ISO14443A_REG)) PUT_STRING_("ISO14443A Register Setting\n");
	Delay(t_10ms);	
}


unsigned char  ISO14443A_REQA(unsigned char  Command)
{
	//Dprintf("ISO14443A_REQA\n\r");

	SPI_Write(REG_BITFRAME, TxLastBits2 | TxLastBits1 | TxLastBits0);	
	SPI_Write(REG_REDUNDANCY, ParityOdd | ParityEn);
	SPI_Write(REG_CONTROL, FlushFIFO);
	SPI_Write(REG_FIFODATA, Command);
	SPI_Write(REG_COMMAND, TRANSCEIVE);

	Delay(t_500us);

	Len = SPI_Read(REG_FIFOLENGTH);
	ERROR = SPI_Read(REG_ERRFLAG);
	SPI_Write(REG_COMMAND, IDLE);
	SPI_Write(0x2E, 0x00);

	
	if((Len == 2) && !(ERROR&ERRFLAG_ParityErr))
	{
		ATQA[0] = SPI_Read(REG_FIFODATA);
		ATQA[1] = SPI_Read(REG_FIFODATA);
		if((RxPRO == PRO_ISO14443A)  &&  (RxCom == COM_ISO14443A_REQA)) 
		{
			PUT_STRING("ISO14443A ATQA = "); UART_HEX2ASCII(ATQA[0]); UART_HEX2ASCII(ATQA[1]); PUT_STRING("\n");
		}
		if((RxPRO == PRO_ISO14443A)  &&  (RxCom == COM_ISO14443A_WUPA)) 
		{
			PUT_STRING("ISO14443A ATQA = "); UART_HEX2ASCII(ATQA[0]); UART_HEX2ASCII(ATQA[1]); PUT_STRING("\n");
		}
		
		return RESPONSE_OK;
	}
	else
	{
		if((RxPRO == PRO_ISO14443A)  &&  (RxCom == COM_ISO14443A_REQA)) PUT_STRING("NO ATQA Response!!\n");
		if((RxPRO == PRO_ISO14443A)  &&  (RxCom == COM_ISO14443A_WUPA)) PUT_STRING("NO ATQA Response!!\n");
		return RESPONSE_FAIL;
	}
}

unsigned char  ISO14443A_AntiCollision(unsigned char  Command)
{
	unsigned char  i, Collision = 1, NVB = 0x20, ByteCount = 0, BitCount = 0, loop_cnt= 0, CollPos;

	
	//Dprintf("ISO14443A_AntiCollision\n\r");

	for(i=0;i<5;i++) ACID[i] = 0x00;
	
	
	SPI_Write(REG_BITFRAME, REG_CLEAR);	
	SPI_Write(REG_REDUNDANCY, ParityOdd| ParityEn);
	
	while(Collision)
	{
		SPI_Write(REG_DECODCONTROL, ZrAfColl | ISO14443A_DeCoding);
		SPI_Write(REG_CONTROL, FlushFIFO);
		SPI_Write(REG_FIFODATA, Command);
		SPI_Write(REG_FIFODATA, NVB);
		
		for(i=0;i<ByteCount;i++) SPI_Write(REG_FIFODATA, ACID[i]);
		
		if(BitCount != 0)
		{
			SPI_Write(REG_FIFODATA, ACID[ByteCount]);
			SPI_Write(REG_BITFRAME, (BitCount<<4) | BitCount);
		}
			
		SPI_Write(REG_COMMAND, TRANSCEIVE);
		
		Delay(t_1ms);
		
		Len = SPI_Read(REG_FIFOLENGTH);
		ERROR = SPI_Read(REG_ERRFLAG);
		SPI_Write(REG_COMMAND, IDLE);
		SPI_Write(0x2E, 0x00);

		if(ERROR & CollErr)
		{
			for(i = ByteCount; i<5; i++) ACID[i] += SPI_Read(REG_FIFODATA);
			
			CollPos = SPI_Read(REG_COLLPOS);
			
			ByteCount += CollPos/8;

			BitCount += CollPos%8;

			if(BitCount>=8){
				ByteCount++;
				BitCount -= 8;

			}
			
			NVB = 0x20 + ((ByteCount<<4) + BitCount);
			
			if(loop_cnt == 10) 
			{
				SPI_Write(REG_COMMAND, IDLE);
				return RESPONSE_FAIL;
			}
			loop_cnt++;
		}
		else
		{
			if(ERROR&ERRFLAG_ParityErr) 
			{
				SPI_Write(REG_COMMAND, IDLE);
				return RESPONSE_FAIL;
			}
			else
			{
				Collision = 0;
				for(i=ByteCount;i<5;i++) ACID[i] += SPI_Read(REG_FIFODATA);
				SPI_Write(REG_BITFRAME, REG_CLEAR);	
				SPI_Write(REG_DECODCONTROL, ISO14443A_DeCoding);
				SPI_Write(REG_COMMAND, IDLE);
				if(RxPRO == PRO_ISO14443A)
				{
					if(RxCom == COM_ISO14443A_AntiCollison_LVEL1) 
					{
						PUT_STRING("ISO14443A Cascade level1 Anticollision = ");
						PUT_STRING("%");
						for(i=0; i<5; i++){UART_HEX2ASCII(ACID[i]); PUT_STRING(" ");}
						PUT_STRING("\n");
					}
					else if(RxCom == COM_ISO14443A_AntiCollison_LVEL2) 
					{
						PUT_STRING("ISO14443A Cascade level2 Anticollision = ");
						PUT_STRING("%");
						for(i=0; i<5; i++){UART_HEX2ASCII(ACID[i]); PUT_STRING(" ");}
						PUT_STRING("\n");
					}
					else if(RxCom == COM_ISO14443A_AntiCollison_LVEL3) 
					{
						PUT_STRING("ISO14443A Cascade level3 Anticollision = "); 
						PUT_STRING("%");
						for(i=0; i<5; i++){UART_HEX2ASCII(ACID[i]);  PUT_STRING(" ");}
						PUT_STRING("\n");
					}
				}
				return RESPONSE_OK;
			}
		}
	}
}

unsigned char  ISO14443A_SELECT(unsigned char  Command)
{
	unsigned char  i, NVB = 0x70;
	
	//Dprintf("ISO14443A_SELECT\n\r");

	SPI_Write(REG_REDUNDANCY, RxCRCE | TxCRCEn | ParityOdd| ParityEn);
	SPI_Write(REG_CONTROL, FlushFIFO);
	SPI_Write(REG_FIFODATA, Command);
	SPI_Write(REG_FIFODATA, NVB);
	for(i = 0; i<5; i++) SPI_Write(REG_FIFODATA, ACID[i]);
	
	SPI_Write(REG_COMMAND, TRANSCEIVE);
	
	Delay(t_2ms);
	
	Len = SPI_Read(REG_FIFOLENGTH);
	ERROR = SPI_Read(REG_ERRFLAG);
	SPI_Write(REG_COMMAND, IDLE);
	SPI_Write(0x2E, 0x00);
	
	
	if((Len == 1) && !(ERROR&ERRFLAG_CRCErr) && !(ERROR&ERRFLAG_ParityErr))
	{
		SAK = SPI_Read(REG_FIFODATA);
		if(SAK&0x04)
		{
			SPI_Write(REG_COMMAND, IDLE);
			if(RxPRO == PRO_ISO14443A)
			{
				if(RxCom == COM_ISO14443A_SELECT_LVEL1) 
				{
					PUT_STRING("ISO14443A Cascade level1 UID Not Complete!!\n"); 
					PUT_STRING("ISO14443A SAK(Select Acknowledge) = "); UART_HEX2ASCII(SAK); PUT_STRING("\n");
				}
				else if(RxCom == COM_ISO14443A_SELECT_LVEL2) 
				{
					PUT_STRING("ISO14443A Cascade level2 UID Not Complete!!\n");
					PUT_STRING("ISO14443A SAK(Select Acknowledge) = "); UART_HEX2ASCII(SAK); PUT_STRING("\n");
				}
				else if(RxCom == COM_ISO14443A_SELECT_LVEL3) 
				{
					PUT_STRING("Please, Check of Software, Hardware, ISO14443A!!\n");
					PUT_STRING("ISO14443A SAK(Select Acknowledge) = "); UART_HEX2ASCII(SAK); PUT_STRING("\n");
				}
			}
			return UID_NOT;
		}
		else
		{
			SPI_Write(REG_COMMAND, IDLE);
			if(RxPRO == PRO_ISO14443A)
			{
				if(RxCom == COM_ISO14443A_SELECT_LVEL1) 
				{
					PUT_STRING("ISO14443A Cascade level1 UID Complete!!\n"); 
					PUT_STRING("ISO14443A SAK(Select Acknowledge) = "); UART_HEX2ASCII(SAK); PUT_STRING("\n");
				}
				else if(RxCom == COM_ISO14443A_SELECT_LVEL2) 
				{
					PUT_STRING("ISO14443A Cascade level2 UID Complete!!\n");
					PUT_STRING("ISO14443A SAK(Select Acknowledge) = "); UART_HEX2ASCII(SAK); PUT_STRING("\n");
				}
				else if(RxCom == COM_ISO14443A_SELECT_LVEL3) 
				{
					PUT_STRING("ISO14443A Cascade level3 UID Complete!!\n");
					PUT_STRING("ISO14443A SAK(Select Acknowledge) = "); UART_HEX2ASCII(SAK); PUT_STRING("\n");
				}
			}
			return RESPONSE_OK;
		}
	}
	else
	{
		SPI_Write(REG_COMMAND, IDLE);
		if(RxPRO == PRO_ISO14443A)
		{
			if(RxCom == COM_ISO14443A_SELECT_LVEL1) 
			{
				PUT_STRING("NO ISO14443A Cascade level1 SELECT Response!!\n"); 
			}
			else if(RxCom == COM_ISO14443A_SELECT_LVEL2) 
			{
				PUT_STRING("NO ISO14443A Cascade level2 SELECT Response!!\n"); 
			}
			else if(RxCom == COM_ISO14443A_SELECT_LVEL3) 
			{
				PUT_STRING("NO ISO14443A Cascade level3 SELECT Response!!\n"); 
			}
		}
		return RESPONSE_FAIL;
	}
}

void ISO14443A_HALT(unsigned char  Command)
{
	//Dprintf("ISO14443A_HALT\n\r");


	SPI_Write(REG_REDUNDANCY, RxCRCE | TxCRCEn | ParityOdd| ParityEn);
	SPI_Write(REG_CONTROL, FlushFIFO);
	SPI_Write(REG_FIFODATA, Command);
	SPI_Write(REG_FIFODATA, 0x00);
	
	SPI_Write(REG_COMMAND, TRANSMIT);
	
	Delay(t_500us);
	SPI_Write(REG_COMMAND, IDLE);
	SPI_Write(0x2E, 0x00);
	if((RxPRO == PRO_ISO14443A)  &&  (RxCom == COM_ISO14443A_HLTA)) 
	{
		PUT_STRING("ISO14443A HLTA Process End!!\n");
	}
}	

extern U8 iso14443a_buf_full_flag;
void ISO14443A(void)
{
	unsigned char  detect = 1;
	unsigned char  Cont, i;
	//Dprintf("ISO14443A\n\r");

	ISO14443A_REG();
	while(detect)
	{
	//TxString0("detect\n\r");
		if(ISO14443A_REQA(COM_ISO14443A_REQA) == RESPONSE_OK)
		{
			if(ISO14443A_AntiCollision(COM_ISO14443A_AntiCollison_LVEL1) == RESPONSE_OK)
			{
				Cont = ISO14443A_SELECT(COM_ISO14443A_AntiCollison_LVEL1);
				if(Cont == UID_NOT)
				{
					for(i=0; i<5; i++) ACID1[i] = ACID[i];
					PUT_STRING_("Cascade level1 UID = ");
					PUT_STRING("%");
					for(i=0; i<5; i++){ UART_HEX2ASCII(ACID1[i]);  PUT_STRING(" ");}
					PUT_STRING("\n");

					if(ISO14443A_AntiCollision(COM_ISO14443A_AntiCollison_LVEL2) == RESPONSE_OK)
					{
						Cont = ISO14443A_SELECT(COM_ISO14443A_AntiCollison_LVEL2);
						if(Cont == UID_NOT)
						{
							for(i=0; i<5; i++) ACID2[i] = ACID[i];
							PUT_STRING_("Cascade level2 UID = ");
							PUT_STRING_("%");
							for(i=0; i<5; i++){ UART_HEX2ASCII(ACID2[i]);  PUT_STRING(" ");}
							PUT_STRING("\n");
							
							if(ISO14443A_AntiCollision(COM_ISO14443A_AntiCollison_LVEL3) == RESPONSE_OK)
							{
								Cont = ISO14443A_SELECT(COM_ISO14443A_AntiCollison_LVEL3);
								if(Cont == UID_NOT)
								{
									for(i=0; i<5; i++) ACID3[i] = ACID[i];
									PUT_STRING_("Cascade level3 UID = ");
									PUT_STRING_("%");
									for(i=0; i<5; i++){ UART_HEX2ASCII(ACID3[i]);  PUT_STRING(" ");}
									PUT_STRING("\n");
									PUT_STRING("YOU Check ISO14443A & HardWare & Firmware\n");
								}
								else if(Cont == RESPONSE_OK)
								{
									for(i=0; i<5; i++) ACID3[i] = ACID[i];
									PUT_STRING_("ISO14443A UID = ");
									PUT_STRING("%");
									for(i=0; i<5; i++){ UART_HEX2ASCII(ACID1[i]);  PUT_STRING(" ");}
									PUT_STRING("%");
									for(i=0; i<5; i++){ UART_HEX2ASCII(ACID2[i]);  PUT_STRING(" ");}
									PUT_STRING("%");
									for(i=0; i<5; i++){ UART_HEX2ASCII(ACID3[i]);  PUT_STRING(" ");}
									PUT_STRING("\n");
									ISO14443A_HALT(COM_ISO14443A_HLTA);
								}
								else 
								{
									PUT_STRING("ISO14443A Cascade level3 SELECT NO Response\n");
								}
							}
						}
						else if(Cont == RESPONSE_OK)
						{
							for(i=0; i<5; i++) ACID2[i] = ACID[i];
							PUT_STRING_("ISO14443A UID = ");
							//PUT_STRING_("%");
							for(i=0; i<5; i++){ UART_HEX2ASCII(ACID1[i]);  Dprintf(" %x" ,ACID1[i]);/*PUT_STRING_(" ");*/}
							//PUT_STRING_("%");
							for(i=0; i<5; i++){ UART_HEX2ASCII(ACID2[i]);  Dprintf(" %x" ,ACID1[i]); /*PUT_STRING_(" ");*/}
							PUT_STRING_("\n");
							ISO14443A_HALT(COM_ISO14443A_HLTA);
						}
						else 
						{
							PUT_STRING("ISO14443A Cascade level2 SELECT NO Response\n");
						}
					}
				}
				else if(Cont == RESPONSE_OK)
				{
				iso14443a_buf_full_flag=1;
					//for(i=0; i<5; i++) ACID[i] = ACID[i];
					//PUT_STRING_("2_ISO14443A UID = ");
					//PUT_STRING_("%");
					//for(i=0; i<5; i++){ /*UART_HEX2ASCII(ACID[i]);*/

						//Dprintf(" %x" ,ACID[i]);
					
						//}
					//PUT_STRING_("\n\r");
					//LCD_ISO14443A_DISPlay();
					ISO14443A_HALT(COM_ISO14443A_HLTA);
				}
				else 
				{
					PUT_STRING("ISO14443A SELECT NO Response\n");
				}
			}			
		}	
		else
		{
			detect = 0;
		}
	}
}

void ISO14443A_LOOP(void)
{
	//Dprintf("ISO14443A_LOOP\n\r");

	while(com_loop)
	{
		ISO14443A();
		TRH031M_INIT();
	}
}
	
	
	
	
	
	
	
	
	
	
				
				
				
				
			
			
			
			
			
			
	
	
		
	
	
	
	
	
