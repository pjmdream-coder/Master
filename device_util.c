#include "deviceIO.h"


/********************************************************************************
 *  OPERATION: 
 *		Filling Memory With some pattern
 *
 *	INPUT:
 *	- buf   :
 *      - val   :
 *      - bytCnt:
 *
 *	RETURN:
 *		- NONE
 *
 ********************************************************************************/
void MemFill(U8* buf, U8 val, U16 bytCnt)
{
	while(bytCnt-->0) *buf++ = val;
	return;
}

/********************************************************************************
 *  OPERATION:
 *		Copy Memory
 *
 *	INPUT:
 *		- pTrg  : target buffer pointer
 *      - pSrc  : source buffer pointer
 *      - bytCnt:
 *
 *	RETURN:
 *		- NONE
 *
 ********************************************************************************/
void MemCopy(U8* pTrg, U8* pSrc, U16 bytCnt)
{
	while(bytCnt-->0) *pTrg++ = *pSrc++;
	return;
}

/******************************************************************************/
/*USB_Delay:	Provides a Delay time  as per the count                       */
/*																			  */
/*	Input:	16 Bit Delay Count												  */
/*	Output: No Output										                  */
/******************************************************************************/

void Delay( U16 time )
{
  U16 i;
  for( ; time > 0; time-- )			// Loop till the Time Count becomes Zero
  for( i = 0; i < 10; i++ );
}

/********************************************************************************
 *  OPERATION:
 *		wait mili-sec
 *
 *	INPUT:
 *		- msec
 *
 *	RETURN:
 *		- RES_OK
 *
 ********************************************************************************/
R8 DEV_WaitMS(U16 msec)
{
    Delay(msec*10);
    return RES_OK;
}

void delay_long(U16 time)
{
  unsigned int i;
  unsigned int j;  
  for(;time>0;time--)
  {
    for(i=0;i<100;i++);
    {
      for(j=0;j<100;j++);    
    }
  }
}

void buzzer_on(U16 Time)
{
  #if 1
    volatile int i;
    for(i=0;i<60;i++){
    BUZZ_ON
    DEV_WaitMS(Time);
    BUZZ_OFF
    DEV_WaitMS(Time);}
  #endif
}

void buzzer_key()    // 도어 열릴때
{
  buzzer_on(1);
  buzzer_on(1);
}

void buzzer_ok()    // 도어 열릴때
{
  buzzer_on(10);   buzzer_on(10);
  buzzer_on(9);    buzzer_on(9);
  buzzer_on(8);    buzzer_on(8);
}

void buzzer_fail()  // 비밀번호 확인 실패시
{
  buzzer_on(6);
  buzzer_on(3);
}

void buzzer_master()    // 도어 열릴때
{
  buzzer_on(3);   buzzer_on(2);
  buzzer_on(3);   buzzer_on(2);
  buzzer_on(3);   buzzer_on(2);
}

void Buz_open(void)
{
  buzzer_on(3);
  buzzer_on(3);
}

void Buz_position(void)
{
  buzzer_on(1);
  buzzer_on(1);
  buzzer_on(1);    
}

void Buz_close(void)
{
  buzzer_on(8);	buzzer_on(8);
  buzzer_on(9); buzzer_on(9);
  buzzer_on(10);
}

void LED_all_on()
{
  key_light_ON
  OK_LED_ON
  FAIL_LED_ON
}

void LED_all_off()
{
  key_light_OFF
  OK_LED_OFF
  FAIL_LED_OFF
}


U8 Check_Key(void)
{
  volatile char res;
  return res;
}

// 숫자 키 입력시 FND ON 하기 위하여
volatile U8 FND_NUM[12]={0xc0,0xf9,0xa4,0x30,0x19,0x92,0x82,0xd8,0x80,0x98,0xbf,0xff};
// 0,1,2,3,4,5,6,7,8,9,-,nothing
void Fnd_ON(U8 num)	
{
  Disable_LCD	
  output(PORTC,FND_NUM[num]);
}

U8 check_battery(void)
{
  U8 bt_level;
  bt_level=0;
  if(bt_level)return 1;//low battery 시
  return 0;
}

void mcu_port_init(void)
{  
  DDRA  = 0x00;
  PORTA = 0xff;               
        
  DDRB  = 0xf7;
  PORTB = 0xf7;            
  
  DDRC  = 0xff;              
  PORTC = 0xff;

  DDRD  = 0xff;            
  PORTD = 0x0E;       
     
  DDRE  = 0x9E;  
  PORTE = 0x00;

  DDRF  = 0x70;          
  PORTF = 0x00;
	
  DDRG  = 0x02;          
  PORTG = 0x18;
}


