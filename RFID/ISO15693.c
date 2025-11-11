/*
********************************************************************************
* 3ALogics Inc.
* 7th Floor, Hyundai-office Bldg., 9-4, Sunae-dong. Bundang-gu, Seongnam-si,
* Gyeonggi-do, 463-783, Korea
*
* (c) Copyright 2007, 3ALogics, Korea
*
* Hardware : RSK-300
* Filename : ISO15693.c
* Version  : 1.0
* Programmer(s): Suk-Byoung Chea
* Created : 2007/12/10
* Description : 
********************************************************************************
*/

#include "common.h"
unsigned char	CCID[10];
extern unsigned char     ERROR;
extern unsigned char   RxCom;
extern unsigned char   RxLen;
	extern unsigned char   RxPRO;


extern unsigned char   com_loop;
extern unsigned char   Len;

void SPI_Write_1( unsigned char  Address,  register unsigned char  Command)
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

unsigned char  SPI_Read_1(unsigned char  Address)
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


void ISO15693_REG(void)
{
	//Analog Setting
	SPI_Write_1(REG_TXCONTROL, MS1 | F100ASK | TX2Inv | TX2RFEN | TX1RFEN);
	SPI_Write_1(REG_CWCONDUCTANCE, CwCon1R);
	//SPI_Write_1(REG_RXCONTROL1, VGAGain18);
	SPI_Write_1(REG_RXCONTROL1, 0x01);

	SPI_Write_1(REG_RXTHRESHOLD, HYR180mv);
	
	//Digital Setting
	SPI_Write_1(REG_CODCONTROL, ISO15693_4TxCoding);
	SPI_Write_1(REG_DECODCONTROL, ISO15693_DeCoding);

	SPI_Write_1(REG_RXWAIT, 0x06);
	SPI_Write_1(REG_REDUNDANCY, CRCB | RxCRCE | TxCRCEn);

	if((RxPRO == PRO_ISO15693)  &&  (RxCom == COM_ISO15693_REG)) PUT_STRING("ISO15693 Register Setting\n");

	Delay(t_5ms);
}

void ISO15693_INVENTORY(unsigned char  *PARAM)
{
	unsigned char  i;
	
	SPI_Write_1(REG_CONTROL, FlushFIFO);
	for(i=0; i<RxLen; i++) SPI_Write_1(REG_FIFODATA, PARAM[i]);
	SPI_Write_1(REG_COMMAND, TRANSCEIVE);

	Delay(t_10ms);

	Len = SPI_Read_1(REG_FIFOLENGTH);
	ERROR = SPI_Read_1(REG_ERRFLAG);
	SPI_Write_1(REG_COMMAND, IDLE);
	SPI_Write_1(0x2E, 0x00);

	if((Len != 0) && !(ERROR&ERRFLAG_CRCErr))
	{
		for(i=0; i<Len; i++) CCID[i] = SPI_Read_1(REG_FIFODATA);
		PUT_STRING("ISO15693 Inventory Response = ");
		PUT_STRING("%");
		for(i=0; i<Len; i++){ UART_HEX2ASCII(CCID[i]); PUT_STRING(" ");}
		PUT_STRING("\n");
	}
	else
	{
		PUT_STRING("ISO15693 Inventory NO Response\n");
	}
	SPI_Write_1(REG_COMMAND, IDLE);
}


void ISO15693_STAYQUIET(unsigned char  *PARAM)
{
	unsigned char  i;
	
	SPI_Write_1(REG_CONTROL, FlushFIFO);
	for(i=0; i<RxLen; i++)SPI_Write_1(REG_FIFODATA, PARAM[i]); 
	for(i=0; i<8; i++)SPI_Write_1(REG_FIFODATA, CCID[i+2]);

	SPI_Write_1(REG_COMMAND, TRANSCEIVE);

	Delay(t_20ms);
	SPI_Write_1(REG_COMMAND, IDLE);
	SPI_Write_1(0x2E, 0x00);

	PUT_STRING("ISO15693 STAY QUIET OK\n");
}


void ISO15693_READ_SINGLE_BLOCK(unsigned char  *PARAM)
{
	unsigned char  i;
	
	SPI_Write_1(REG_CONTROL, FlushFIFO);
	for(i=0; i<RxLen; i++) SPI_Write_1(REG_FIFODATA, PARAM[i]);
	SPI_Write_1(REG_COMMAND, TRANSCEIVE);

	Delay(t_20ms);

	Len = SPI_Read_1(REG_FIFOLENGTH);
	ERROR = SPI_Read_1(REG_ERRFLAG);
	SPI_Write_1(REG_COMMAND, IDLE);
	SPI_Write_1(0x2E, 0x00);

	if((Len != 0) && !(ERROR&ERRFLAG_CRCErr))
	{
		PUT_STRING("ISO15693 READ SINGLE BLOCK Response = ");
		for(i=0; i<Len; i++) UART_HEX2ASCII(SPI_Read_1(REG_FIFODATA));
		PUT_STRING("\n");
	}
	else
	{
		PUT_STRING("ISO15693 READ SINGLE BLOCK NO Response\n");
	}
	SPI_Write_1(REG_COMMAND, IDLE);
}


void ISO15693_WRITE_SINGLE_BLOCK(unsigned char  *PARAM)
{
	unsigned char  i;
	
	SPI_Write_1(REG_CONTROL, FlushFIFO);
	for(i=0; i<RxLen; i++) SPI_Write_1(REG_FIFODATA, PARAM[i]);
	SPI_Write_1(REG_COMMAND, TRANSCEIVE);

	Delay(t_20ms);

	Len = SPI_Read_1(REG_FIFOLENGTH);
	ERROR = SPI_Read_1(REG_ERRFLAG);
	SPI_Write_1(REG_COMMAND, IDLE);
	SPI_Write_1(0x2E, 0x00);

	if((Len != 0) && !(ERROR&ERRFLAG_CRCErr))
	{
		PUT_STRING("ISO15693 WRITE SINGLE BLOCK Response = ");
		for(i=0; i<Len; i++) UART_HEX2ASCII(SPI_Read_1(REG_FIFODATA));
		PUT_STRING("\n");
	}
	else
	{
		PUT_STRING("ISO15693 WRITE SINGLE BLOCK NO Response\n");
	}
	SPI_Write_1(REG_COMMAND, IDLE);
}

void ISO15693_LOCK_BLOCK(unsigned char  *PARAM)
{
	unsigned char  i;
	
	SPI_Write_1(REG_CONTROL, FlushFIFO);
	for(i=0; i<RxLen; i++) SPI_Write_1(REG_FIFODATA, PARAM[i]);
	SPI_Write_1(REG_COMMAND, TRANSCEIVE);

	Delay(t_20ms);

	Len = SPI_Read_1(REG_FIFOLENGTH);
	ERROR = SPI_Read_1(REG_ERRFLAG);
	SPI_Write_1(REG_COMMAND, IDLE);
	SPI_Write_1(0x2E, 0x00);

	if((Len != 0) && !(ERROR&ERRFLAG_CRCErr))
	{
		PUT_STRING("ISO15693 LOCK BLOCK Response = ");
		for(i=0; i<Len; i++) UART_HEX2ASCII(SPI_Read_1(REG_FIFODATA));
		PUT_STRING("\n");
	}
	else
	{
		PUT_STRING("ISO15693 LOCK BLOCK NO Response\n");
	}
	SPI_Write_1(REG_COMMAND, IDLE);
}




void ISO15693_READ_MULTIPLE_BLOCKS(unsigned char  *PARAM)
{
	unsigned char  i;
	
	SPI_Write_1(REG_CONTROL, FlushFIFO);
	for(i=0; i<RxLen; i++) SPI_Write_1(REG_FIFODATA, PARAM[i]);
	SPI_Write_1(REG_COMMAND, TRANSCEIVE);

	for(i=0;i<6; i++) Delay(t_50ms);

	Len = SPI_Read_1(REG_FIFOLENGTH);
	ERROR = SPI_Read_1(REG_ERRFLAG);
	SPI_Write_1(REG_COMMAND, IDLE);
	SPI_Write_1(0x2E, 0x00);

	if((Len != 0) && !(ERROR&ERRFLAG_CRCErr))
	{
		PUT_STRING("ISO15693 READ MULTIPLE BLOCKS Response = ");
		for(i=0; i<Len; i++) UART_HEX2ASCII(SPI_Read_1(REG_FIFODATA));
		PUT_STRING("\n");
	}
	else
	{
		PUT_STRING("ISO15693 READ MULTIPLE BLOCKS NO Response\n");
	}
	SPI_Write_1(REG_COMMAND, IDLE);
}


void ISO15693_SELECT(unsigned char  *PARAM)
{
	unsigned char  i;
	
	SPI_Write_1(REG_CONTROL, FlushFIFO);
	for(i=0; i<RxLen; i++) SPI_Write_1(REG_FIFODATA, PARAM[i]);
	for(i=0; i<8; i++) SPI_Write_1(REG_FIFODATA, CCID[i+2]);	

	SPI_Write_1(REG_COMMAND, TRANSCEIVE);

	Delay(t_20ms);

	Len = SPI_Read_1(REG_FIFOLENGTH);
	ERROR = SPI_Read_1(REG_ERRFLAG);
	SPI_Write_1(REG_COMMAND, IDLE);
	SPI_Write_1(0x2E, 0x00);

	if((Len != 0) && !(ERROR&ERRFLAG_CRCErr))
	{
		PUT_STRING("ISO15693 SELECT Response = ");
		for(i=0; i<Len; i++) UART_HEX2ASCII(SPI_Read_1(REG_FIFODATA));
		PUT_STRING("\n");
	}
	else
	{
		PUT_STRING("ISO15693 SELECT NO Response\n");
	}
	SPI_Write_1(REG_COMMAND, IDLE);
}

void ISO15693_RESETTOREADY(unsigned char  *PARAM)
{
	unsigned char  i;
	
	SPI_Write_1(REG_CONTROL, FlushFIFO);
	for(i=0; i<RxLen; i++) SPI_Write_1(REG_FIFODATA, PARAM[i]);
	for(i=0; i<8; i++) SPI_Write_1(REG_FIFODATA, CCID[i+2]);	

	SPI_Write_1(REG_COMMAND, TRANSCEIVE);

	Delay(t_20ms);

	Len = SPI_Read_1(REG_FIFOLENGTH);
	ERROR = SPI_Read_1(REG_ERRFLAG);
	SPI_Write_1(REG_COMMAND, IDLE);
	SPI_Write_1(0x2E, 0x00);

	if((Len != 0) && !(ERROR&ERRFLAG_CRCErr))
	{
		PUT_STRING("ISO15693 RESET TO READY Response = ");
		for(i=0; i<Len; i++) UART_HEX2ASCII(SPI_Read_1(REG_FIFODATA));
		PUT_STRING("\n");
	}
	else
	{
		PUT_STRING("ISO15693 RESET TO READY NO Response\n");
	}
	SPI_Write_1(REG_COMMAND, IDLE);
}

void ISO15693_WITE_AFI(unsigned char  *PARAM)
{
	unsigned char  i;
	
	SPI_Write_1(REG_CONTROL, FlushFIFO);
	for(i=0; i<RxLen; i++) SPI_Write_1(REG_FIFODATA, PARAM[i]);
	for(i=0; i<8; i++) SPI_Write_1(REG_FIFODATA, CCID[i+2]);	

	SPI_Write_1(REG_COMMAND, TRANSCEIVE);

	Delay(t_20ms);

	Len = SPI_Read_1(REG_FIFOLENGTH);
	ERROR = SPI_Read_1(REG_ERRFLAG);
	SPI_Write_1(REG_COMMAND, IDLE);
	SPI_Write_1(0x2E, 0x00);

	if((Len != 0) && !(ERROR&ERRFLAG_CRCErr))
	{
		PUT_STRING("ISO15693 WITE AFI Response = ");
		for(i=0; i<Len; i++) UART_HEX2ASCII(SPI_Read_1(REG_FIFODATA));
		PUT_STRING("\n");

	}
	else
	{
		PUT_STRING("ISO15693 WITE AFI NO Response\n");
	}
	SPI_Write_1(REG_COMMAND, IDLE);
}

void ISO15693_LOCK_AFI_BLOCK(unsigned char  *PARAM)
{
	unsigned char  i;
	
	SPI_Write_1(REG_CONTROL, FlushFIFO);
	for(i=0; i<RxLen; i++) SPI_Write_1(REG_FIFODATA, PARAM[i]);
	for(i=0; i<8; i++) SPI_Write_1(REG_FIFODATA, CCID[i+2]);	

	SPI_Write_1(REG_COMMAND, TRANSCEIVE);

	Delay(t_20ms);

	Len = SPI_Read_1(REG_FIFOLENGTH);
	ERROR = SPI_Read_1(REG_ERRFLAG);
	SPI_Write_1(REG_COMMAND, IDLE);
	SPI_Write_1(0x2E, 0x00);

	if((Len != 0) && !(ERROR&ERRFLAG_CRCErr))
	{
		PUT_STRING("ISO15693 LOCK AFI BLOCK Response = ");
		for(i=0; i<Len; i++) UART_HEX2ASCII(SPI_Read_1(REG_FIFODATA));
		PUT_STRING("\n");

	}
	else
	{
		PUT_STRING("ISO15693 LOCK AFI BLOCK NO Response\n");
	}
	SPI_Write_1(REG_COMMAND, IDLE);
}

void ISO15693_WITE_DSFID(unsigned char  *PARAM)
{
	unsigned char  i;
	
	SPI_Write_1(REG_CONTROL, FlushFIFO);
	for(i=0; i<RxLen; i++) SPI_Write_1(REG_FIFODATA, PARAM[i]);
	for(i=0; i<8; i++) SPI_Write_1(REG_FIFODATA, CCID[i+2]);	

	SPI_Write_1(REG_COMMAND, TRANSCEIVE);

	Delay(t_20ms);

	Len = SPI_Read_1(REG_FIFOLENGTH);
	ERROR = SPI_Read_1(REG_ERRFLAG);
	SPI_Write_1(REG_COMMAND, IDLE);
	SPI_Write_1(0x2E, 0x00);

	if((Len != 0) && !(ERROR&ERRFLAG_CRCErr))
	{
		PUT_STRING("ISO15693 WITE DSFID Response = ");
		for(i=0; i<Len; i++) UART_HEX2ASCII(SPI_Read_1(REG_FIFODATA));
		PUT_STRING("\n");
	}
	else
	{
		PUT_STRING("ISO15693 WITE DSFID NO Response\n");
	}
	SPI_Write_1(REG_COMMAND, IDLE);
}		


void ISO15693_LOCK_DSFID(unsigned char  *PARAM)
{
	unsigned char  i;
	
	SPI_Write_1(REG_CONTROL, FlushFIFO);
	for(i=0; i<RxLen; i++) SPI_Write_1(REG_FIFODATA, PARAM[i]);
	for(i=0; i<8; i++) SPI_Write_1(REG_FIFODATA, CCID[i+2]);	

	SPI_Write_1(REG_COMMAND, TRANSCEIVE);

	Delay(t_20ms);

	Len = SPI_Read_1(REG_FIFOLENGTH);
	ERROR = SPI_Read_1(REG_ERRFLAG);
	SPI_Write_1(REG_COMMAND, IDLE);
	SPI_Write_1(0x2E, 0x00);

	if((Len != 0) && !(ERROR&ERRFLAG_CRCErr))
	{
		PUT_STRING("ISO15693 LOCK DSFID Response = ");
		for(i=0; i<Len; i++) UART_HEX2ASCII(SPI_Read_1(REG_FIFODATA));
		PUT_STRING("\n");
	}
	else
	{
		PUT_STRING("ISO15693 LOCK DSFID NO Response\n");
	}
	SPI_Write_1(REG_COMMAND, IDLE);
}

void ISO15693_GET_SYSTEM_INFORMATION(unsigned char  *PARAM)
{
	unsigned char  i;
	
	SPI_Write_1(REG_CONTROL, FlushFIFO);
	for(i=0; i<RxLen; i++) SPI_Write_1(REG_FIFODATA, PARAM[i]);

	SPI_Write_1(REG_COMMAND, TRANSCEIVE);

	Delay(t_20ms);

	Len = SPI_Read_1(REG_FIFOLENGTH);
	ERROR = SPI_Read_1(REG_ERRFLAG);
	SPI_Write_1(REG_COMMAND, IDLE);
	SPI_Write_1(0x2E, 0x00);

	if((Len != 0) && !(ERROR&ERRFLAG_CRCErr))
	{
		PUT_STRING("ISO15693 GET SYSTEM INFORMATION Response = ");
		for(i=0; i<Len; i++) UART_HEX2ASCII(SPI_Read_1(REG_FIFODATA));
		PUT_STRING("\n");
	}
	else
	{
		PUT_STRING("ISO15693 GET SYSTEM INFORMATION NO Response\n");
	}
	SPI_Write_1(REG_COMMAND, IDLE);
}

void ISO15693_GET_MULTIPLE_BLOCKSE_CURITY_STATUS(unsigned char  *PARAM)
{
	unsigned char  i;
	
	SPI_Write_1(REG_CONTROL, FlushFIFO);
	for(i=0; i<RxLen; i++) SPI_Write_1(REG_FIFODATA, PARAM[i]);
	SPI_Write_1(REG_COMMAND, TRANSCEIVE);

	for(i=0;i<6; i++) Delay(t_50ms);

	Len = SPI_Read_1(REG_FIFOLENGTH);
	ERROR = SPI_Read_1(REG_ERRFLAG);
	SPI_Write_1(REG_COMMAND, IDLE);
	SPI_Write_1(0x2E, 0x00);

	if((Len != 0) && !(ERROR&ERRFLAG_CRCErr))
	{
		PUT_STRING("ISO15693 GET MULTIPLE BLOCKSE CURITY STATUS Response = ");
		for(i=0; i<Len; i++) UART_HEX2ASCII(SPI_Read_1(REG_FIFODATA));
		PUT_STRING("\n");
	}
	else
	{
		PUT_STRING("ISO15693 READ MULTIPLE BLOCKS NO Response\n");
	}
	SPI_Write_1(REG_COMMAND, IDLE);
}
		



extern U8 iso15693_buf_full_flag;
void ISO15693_UID(unsigned char  SELECT)
{
	unsigned char  i;
	SPI_Write_1(REG_CONTROL, FlushFIFO);
	if(SELECT == 1) SPI_Write_1(REG_FIFODATA, 0x36);
	else  SPI_Write_1(REG_FIFODATA, 0x16);

	SPI_Write_1(REG_FIFODATA, COM_ISO15693_INVENTORY);
	SPI_Write_1(REG_FIFODATA, 0x00);
	SPI_Write_1(REG_FIFODATA, 0x00);

	SPI_Write_1(REG_COMMAND, TRANSCEIVE);

	Delay(t_10ms);

	Len = SPI_Read_1(REG_FIFOLENGTH);
	ERROR = SPI_Read_1(REG_ERRFLAG);
	SPI_Write_1(REG_COMMAND, IDLE);
	SPI_Write_1(0x2E, 0x00);
	
	if((Len == 0x0A) && !(ERROR&ERRFLAG_CRCErr))
	{
		for(i=0; i<Len; i++) CCID[i] = SPI_Read_1(REG_FIFODATA);
		  iso15693_buf_full_flag=1;
		//Dprintf("ISO15693 UID = ");
		//PUT_STRING("%");
		//for(i=0; i<Len; i++){ UART_HEX2ASCII(CCID[i]); Dprintf(" %x",CCID[i]);  PUT_STRING(" ");}
		//PUT_STRING("\n");
		//LCD_ISO15693_DISPlay();
	}
	SPI_Write_1(REG_COMMAND, IDLE);
}




void ISO15693_EOF(void)
{
	unsigned char  i;
	SPI_Write_1(REG_CONTROL, FlushFIFO);
	SPI_Write_1(REG_COMMAND, TRANSCEIVE);
	
	Delay(t_2ms);
	if(SPI_Read_1(REG_FIFOLENGTH) == 0x00)
	{
		SPI_Write_1(REG_COMMAND, IDLE);
		return;
	}
	Delay(t_8ms);
	
	Len = SPI_Read_1(REG_FIFOLENGTH);
	ERROR = SPI_Read_1(REG_ERRFLAG);
	SPI_Write_1(REG_COMMAND, IDLE);
	SPI_Write_1(0x2E, 0x00);
	
	if((Len == 0x0A) && !(ERROR&ERRFLAG_CRCErr))
	{
		//for(i=0; i<Len; i++) CCID[i] = Read(REG_FIFODATA);
		PUT_STRING("ISO15693 UID = ");
		PUT_STRING("%");
		//for(i=0; i<Len; i++){ UART_HEX2ASCII(CCID[i]);   PUT_STRING(" ");}
		for(i=0; i<Len; i++){ UART_HEX2ASCII(SPI_Read_1(REG_FIFODATA));   PUT_STRING(" ");}
		PUT_STRING("\n");
		//LCD_ISO15693_DISPlay();
	}
	SPI_Write_1(REG_COMMAND, IDLE);
}	
	
void ISO15693(void)
{
	unsigned char  slot;
	
	ISO15693_REG();
	ISO15693_UID(1);
	
	if(ERROR&0x01)
	{
		ISO15693_UID(0);
		for(slot=0; slot<15; slot++) ISO15693_EOF();
	}
}

void ISO15693_LOOP(void)
{
	while(com_loop)
	{
		ISO15693();
	}
}




