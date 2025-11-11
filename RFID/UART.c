/*
********************************************************************************
* 3ALogics Inc.
* 7th Floor, Hyundai-office Bldg., 9-4, Sunae-dong. Bundang-gu, Seongnam-si,
* Gyeonggi-do, 463-783, Korea
*
* (c) Copyright 2007, 3ALogics, Korea
*
* Hardware : RSK-300
* Filename : UART.c
* Version  : 1.0
* Programmer(s): Suk-Byoung Chea
* Created : 2007/12/10
* Description : 
********************************************************************************
*/
#include "common.h"

#define CheckSum_OK			0xAA
#define CheckSum_FAIL		0xFF

#define BEL			0x07
#define BS			0x08
#define LF			0x0A
#define CR			0x0D
#define ESC			0x1B

#define	STX			0x02
#define	ETX			0x03


#if 0
void UART_INIT(int BAUD)
{
	RCAP2H	= (BYTE)(BAUD>>8);
	RCAP2L	= (BYTE)BAUD;
	
	T2CON	= 0x34;
	SCON	= 0x50;
	ES 	= 1; 
}

void UART_PUTCH(char Txdata)
{	
	SBUF=Txdata;		
	TxWait=1;
	while(TxWait==1);
}

void UART_HEX2ASCII(char SD)
{
	BYTE temp;

	temp = SD;
	temp &= 0xf0;   
	temp >>= 4;
	if(temp >= 10) 
	{
		temp += 7;    
	}
	temp += '0'; 
	
	UART_PUTCH(temp);
		
	temp=SD;
 
   	temp &= 0x0f;
    if(temp >= 10) 	
	{
		temp += 7;  
	}
	temp += '0';
	UART_PUTCH(temp);
}


void PUT_STRING(const char *str)
{
	int cnt;
	int temp = 0;
	for(cnt=0; *(str+cnt) !=0; cnt++)
	{
		if(*(str+cnt)=='\a') UART_PUTCH(BEL);
		if(*(str+cnt)=='\b') UART_PUTCH(BS);
		if(*(str+cnt)=='\n') //UART_PUTCH(LF);
		if(*(str+cnt)=='\r') UART_PUTCH(CR);
		UART_PUTCH(*(str+cnt));
	}
}


//-----------------------------------------------------------------------
// UART Interrupt Fucntions
//-----------------------------------------------------------------------
void serial(void) interrupt 4
{	
	unsigned char Rxdata, CheckSum;

	if(RI==1)
	{		
		RI = 0;
		Rxdata = SBUF;

		switch(RxAddr)
		{	
			case -4	:	CheckSum=Rxdata;							 
					if(Rxdata==STX) RxAddr++;
					else 
					{
						com_loop = 0;
						RxAddr = RX_ADDR_INIT;	
						RxState = STX_ERROR;
					}
					break;

			case -3	:	RxPRO = Rxdata;
					CheckSum = CheckSum^Rxdata;
					RxAddr++;
					break;

			case -2	:	RxLen = Rxdata;
					CheckSum = CheckSum^Rxdata;
					RxAddr++;
					break;

			case -1	:	RxCom = Rxdata;
					CheckSum = CheckSum^Rxdata;
					RxAddr++;
					break;

			default	: 
					RxBuf[RxAddr] = Rxdata; 
					CheckSum = CheckSum^Rxdata;
					RxAddr++;
					if(RxAddr == RxLen + 1)
					{
						if(Rxdata != ETX)
						{
							com_loop = 0;	
							RxState  = ETX_ERROR;
						}	
					}
					else if(RxAddr == RxLen + 2)
					{
						RxAddr   = RX_ADDR_INIT; 
						com_loop = 0;
						if(CheckSum == 0x00)
						{
							Active   = 1;
							RxState  = UART_IDLE;	
						}
						else 
						{	
							RxState  = CheckSum_ERROR;
						}
					}
					break;											
		}					
	}
	else 
	{
		TI = 0;
		TxWait = 0;
	}
}
#endif
