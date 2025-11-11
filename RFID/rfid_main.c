/*
********************************************************************************
* 3ALogics Inc.
* 7th Floor, Hyundai-office Bldg., 9-4, Sunae-dong. Bundang-gu, Seongnam-si,
* Gyeonggi-do, 463-783, Korea
*
* (c) Copyright 2007, 3ALogics, Korea
*
* Hardware : RSK-300
* Filename : Inside.c
* Version  : 1.0
* Programmer(s): Suk-Byoung Chea
* Created : 2007/12/10
* Description : 
********************************************************************************
*/
#define _SET_GLOBAL_
#include "common.h"

unsigned char   Active;
unsigned char   ERROR;
unsigned char   INTER_SEL;	
unsigned char   Menual;

unsigned char   RxCom;
unsigned char   RxLen;
unsigned char   RxPRO;
unsigned char   RxState;

			 
unsigned char   com_loop;
unsigned char   Len;
void test(void)
{
TxString0("123\n\r");
}

void rfid_start(void)
{
	System_Init();

	while(1)
	{
		if(Active)
		{
			Active = 0;
			RSKRunFucntions();
		}
		UART_ERROR_MESSAGE();
	}
}
