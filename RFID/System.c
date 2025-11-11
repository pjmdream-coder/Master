/*
********************************************************************************
* 3ALogics Inc.
* 7th Floor, Hyundai-office Bldg., 9-4, Sunae-dong. Bundang-gu, Seongnam-si,
* Gyeonggi-do, 463-783, Korea
*
* (c) Copyright 2007, 3ALogics, Korea
*
* Hardware : RSK-300
* Filename : System.h
* Version  : 1.0
* Programmer(s): Suk-Byoung Chea
* Created : 2007/10/29
* Description : 
********************************************************************************
*/

#include "common.h"

extern unsigned char   Active;
extern unsigned char   ERROR;
extern unsigned char   INTER_SEL;
extern unsigned char   Menual;
extern unsigned char   RxCom;
extern unsigned char   RxPRO;
extern unsigned char   RxState;				
extern unsigned char   com_loop;

unsigned char   RxAddr;
unsigned char   RxBuf[25];



void System_Init(void)
{
	//AUXR = 0x10;
	//Interrupt Enable
	//EA = 1;
	//UART inital
	RxState  = UART_IDLE;
	RxAddr   = RX_ADDR_INIT;
	//UART_INIT(BAUD_9600);
	Menual   = 0;
	//LCD initial & Display
	//LCD_INIT();
	//LCD_INIT_DISPlay();
	
	//TRH033M inital
	INTER_SEL = ser_inter;
	TRH031M_INIT();
	
	
	PUT_STRING("RSK-100 Inital OK!!\n");
	
	Active = 1;
	RxPRO = PRO_ETC;
	RxCom = COM_TRH031M_SUPPORT_ALL;

}

void UART_ERROR_MESSAGE(void)
{
	if(RxState == STX_ERROR)
	{
		RxState  = UART_IDLE;
		RxAddr   = RX_ADDR_INIT; 
		PUT_STRING("STX ERROR: Please Check\n");
	}
	else if(RxState == ETX_ERROR)
	{
		RxState  = UART_IDLE;
		RxAddr   = RX_ADDR_INIT; 
		PUT_STRING("ETX ERROR: Please Check\n");
	}
	else if(RxState == CheckSum_ERROR)
	{
		RxState  = UART_IDLE;
		RxAddr   = RX_ADDR_INIT; 
		PUT_STRING("CheckSum ERROR: Please Check\n");
	}
}

void TRH031M_SUPPORT_ALL(void)
{
	while(1)
	{

		ISO14443A();
		ISO14443B();
		ISO15693();
		TAGIT();
		TRH031M_INIT();
	}
}	

void RSKRunFucntions(void)
{
	if(RxPRO == PRO_ETC)
	{
		switch(RxCom)
		{
			case COM_TRH031M_SUPPORT_ALL						: com_loop = 1; TRH031M_SUPPORT_ALL(); break;
			case COM_TRH031M_REG_READ							: PUT_STRING("REG Read = ");PUT_STRING("%");UART_HEX2ASCII(SPI_Read(RxBuf[0]));PUT_STRING("\n"); break;
			case COM_TRH031M_REG_WRITE							: SPI_Write(RxBuf[0], RxBuf[1]); 
																  PUT_STRING("TRH031M REG Write(");
																  UART_HEX2ASCII(RxBuf[0]);
																  PUT_STRING(") OK\n");													  
																  break;
			case COM_TRH031M_INT_PAR							: INTER_SEL = Par_inter; TRH031M_INIT(); PUT_STRING("TRH031M Parallel  Interface OK\n");break;
			case COM_TRH031M_INT_SER							: INTER_SEL = ser_inter; TRH031M_INIT(); PUT_STRING("TRH031M SPI Interface OK\n");break;


			default												: PUT_STRING("Not Support Command !\n");  break;
		}
	}	
	else if(RxPRO == PRO_ISO14443A)
	{
		switch(RxCom)
		{
			case COM_ISO14443A_REG								: ISO14443A_REG();/* LCD_INIT_DISPlay();*/ break;
			case COM_ISO14443A_REQA								: ISO14443A_REQA(COM_ISO14443A_REQA); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO14443A_WUPA								: ISO14443A_REQA(COM_ISO14443A_WUPA); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO14443A_AntiCollison_LVEL1				: ISO14443A_AntiCollision(COM_ISO14443A_AntiCollison_LVEL1); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO14443A_AntiCollison_LVEL2				: ISO14443A_AntiCollision(COM_ISO14443A_AntiCollison_LVEL2); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO14443A_AntiCollison_LVEL3				: ISO14443A_AntiCollision(COM_ISO14443A_AntiCollison_LVEL3); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO14443A_SELECT_LVEL1						: ISO14443A_SELECT(COM_ISO14443A_AntiCollison_LVEL1); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO14443A_SELECT_LVEL2						: ISO14443A_SELECT(COM_ISO14443A_AntiCollison_LVEL2); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO14443A_SELECT_LVEL3						: ISO14443A_SELECT(COM_ISO14443A_AntiCollison_LVEL3); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO14443A_HLTA								: ISO14443A_HALT(COM_ISO14443A_HLTA); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO14443A									: ISO14443A(); TRH031M_INIT(); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO14443A_LOOP								: com_loop = 1; ISO14443A_LOOP(); /* LCD_INIT_DISPlay();*/ break;
			default												: PUT_STRING("Not ISO14443A Support Command !!\n");  break;
		}
	}
	else if(RxPRO == PRO_ISO14443B)
	{
		switch(RxCom)
		{
			case COM_ISO14443B_REG								: ISO14443B_REG(); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO14443B_REQB								: ISO14443B_REQB(COM_ISO14443B_REQB); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO14443B_WUPB								: ISO14443B_REQB(COM_ISO14443B_WUPB); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO14443B_ATTRIB							: ISO14443B_ATTRIB(COM_ISO14443B_ATTRIB);/* LCD_INIT_DISPlay();*/ break;
			case COM_ISO14443B_HLTA								: ISO14443B_HLTB(COM_ISO14443B_HLTA); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO14443B									: ISO14443B(); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO14443B_LOOP								: com_loop = 1; ISO14443B_LOOP(); /* LCD_INIT_DISPlay();*/ break;
			default												: PUT_STRING("Not ISO14443B Support Command !!\n"); break;
		}
	 }
	 else if(RxPRO == PRO_ISO15693)
	 {
	 	switch(RxCom)
		{
			case COM_ISO15693_REG								: ISO15693_REG(); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO15693_INVENTORY							: ISO15693_INVENTORY(RxBuf); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO15693_STAYQUIET							: ISO15693_STAYQUIET(RxBuf); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO15693_READSINGLEBLOCK					: ISO15693_READ_SINGLE_BLOCK(RxBuf); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO15693_WRITESINGLEBLOCK					: ISO15693_WRITE_SINGLE_BLOCK(RxBuf);/* LCD_INIT_DISPlay();*/ break;
			case COM_ISO15693_LOCKBLOCK							: ISO15693_LOCK_BLOCK(RxBuf); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO15693_READMULTIPLEBLOCKS				: ISO15693_READ_MULTIPLE_BLOCKS(RxBuf);/* LCD_INIT_DISPlay();*/ break;
			//case COM_ISO15693_WRITEMULTIPLEBLOCKS				: ISO15693_FUNTION_ALL(RxBuf); break;
			case COM_ISO15693_SELECT							: ISO15693_SELECT(RxBuf); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO15693_RESETTOREADY						: ISO15693_RESETTOREADY(RxBuf); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO15693_WRITEAFI							: ISO15693_WITE_AFI(RxBuf);/* LCD_INIT_DISPlay();*/ break;
			case COM_ISO15693_LOCKAFI							: ISO15693_LOCK_AFI_BLOCK(RxBuf); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO15693_WRITEDSFID						: ISO15693_WITE_DSFID(RxBuf);/* LCD_INIT_DISPlay();*/ break;
			case COM_ISO15693_LOCKDSFID							: ISO15693_LOCK_DSFID(RxBuf); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO15693_GETSYSTEMINFORMATION				: ISO15693_GET_SYSTEM_INFORMATION(RxBuf); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO15693_GETMULTIPLEBLOCKSECURITYSTATUS	: ISO15693_GET_MULTIPLE_BLOCKSE_CURITY_STATUS(RxBuf); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO15693									: ISO15693(); /* LCD_INIT_DISPlay();*/ break;
			case COM_ISO15693_LOOP								: com_loop = 1; ISO15693_LOOP(); /* LCD_INIT_DISPlay();*/ break;
			default												: PUT_STRING("Not ISO15693 Support Command !!\n"); break;
			
		}
	}
	else if(RxPRO == PRO_TAGIT)
	{
		switch(RxCom)
		{
			case COM_TAGIT_REG									: Tagit_REG(); /* LCD_INIT_DISPlay();*/ break;
			case COM_TAGIT_GET_BLOCK							: TAGIT_GET_BLOCK(RxBuf); /* LCD_INIT_DISPlay();*/ break;
			case COM_TAGIT_GET_VERSION							: TAGIT_GET_VERSION(RxBuf); /* LCD_INIT_DISPlay();*/ break;
			case COM_TAGIT_PUT_BLOCK							: TAGIT_PUT_BLOCK(RxBuf); /* LCD_INIT_DISPlay();*/ break;
			case COM_TAGIT_PUT_BLOCK_LOCK						: TAGIT_PUT_BLOCK_LOCK(RxBuf); /* LCD_INIT_DISPlay();*/ break;
			case COM_TAGIT_LOCK_BLOCK							: TAGIT_LOCK_BLOCK(RxBuf); /* LCD_INIT_DISPlay();*/ break;
			case COM_TAGIT										: TAGIT();/* LCD_INIT_DISPlay();*/ break;
			case COM_TAGIT_LOOP									: com_loop = 1; TAGIT_LOOP(); /* LCD_INIT_DISPlay();*/ break;
			default												: PUT_STRING("Not Tag-It Supprot Command !!\n"); break;
		}
	}
	else PUT_STRING("Not Support Protocol!!!\n");
}                                                                                                                               
                                                                                                                                
                                                                                                                                
                                                                                                                                
                                                                                                                                
                                                                                                                                
