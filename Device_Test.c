#include "deviceIO.h"

volatile U8 FND_NUMBER[11]={0xc0,0xf9,0xa4,0x30,0x19,0x92,0x82,0xd8,0x80,0x98,0xbf};

/*
void Fnd_ON(U8 num)
{
  Enable_FND
  Disable_LCD
  output(PORTC,FND_NUMBER[num]);	
}
*/

void Fnd_TEST(U8 count)
{
  U8 i,j;
  Enable_FND
  Disable_LCD
  DEV_WaitMS(50000);
  for(j=0;j<count;j++)
  {
    for(i=0;i<10;i++)
    {
      output(PORTC,FND_NUMBER[i]);
      buzzer_on(100);										DEV_WaitMS(30000);
    }
  }	
}

void led_test(U8 count)
{
  U8 i;
  for(i=0;i<count;i++)
  {
    OK_LED_ON
    DEV_WaitMS(10000);
    OK_LED_OFF
    DEV_WaitMS(10000);
    FAIL_LED_ON
    DEV_WaitMS(10000);
    FAIL_LED_OFF
    DEV_WaitMS(10000);
  }		
}

void buz_test(U8 count)
{
  U8 i;
  for(i=0;i<count;i++)
  {
    BUZZ_ON
    DEV_WaitMS(10000);
    BUZZ_OFF
    DEV_WaitMS(10000);								
  }		
}

//스위치가 on 시마다  open.clode 동작반복한다..

#if 0

int CHECK_OPEN(void)
{
int res;
res= (PINE&0x40);
if(res==0x40)return 1;
return 0;
}


int CHECK_CLOSE(void)
{
int res;
res= (PINE&0x80);
if(res==0x80)return 1;
return 0;
}

void check_motor(void)
{
 volatile U8 res,open_res,close_res;
 test:
while(1)
{
res=check_switch();//스위치가 눌려는지 채크..
if(!res){//스위치가 눌린상태..
buzzer_on(100);
open_res=CHECK_OPEN();
close_res=CHECK_CLOSE();
	                        //yellow-low-close   h-open
	                                                
		if((!open_res)&&(close_res)){          //close state..
				OK_LED_ON
				MOTOR_ON  //close 상태이면  	
#if 0
				do{
					open_res=CHECK_OPEN(); 
					close_res=CHECK_CLOSE();

					}while((open_res)&&(!close_res));
#else
	while(1){
	open_res=CHECK_OPEN(); 
	close_res=CHECK_CLOSE();
	if((open_res)&&(!close_res)){
	MOTOR_OFF
	OK_LED_OFF
	break;
}
	}				
#endif
goto test;
			

			}

		if((open_res)&&(close_res)){
		           MOTOR_ON 

		            OK_LED_ON 	
		            FAIL_LED_ON
#if 0
				do{
					open_res=CHECK_OPEN(); 
					close_res=CHECK_CLOSE();

					}while((!open_res)||(!close_res));
#else
while(1){
	open_res=CHECK_OPEN(); 
	close_res=CHECK_CLOSE();
	if((!open_res)||(!close_res)){
        MOTOR_OFF
        OK_LED_OFF
	FAIL_LED_OFF
	break;
	}				
#endif
goto test;			
				
		}
			
			
			

			}
         
		if((open_res)&&(!close_res)) {          //OPEN state..
				FAIL_LED_ON
				MOTOR_ON  //close 상태이면  	
#if 0
				do{
					open_res=CHECK_OPEN(); 
					close_res=CHECK_CLOSE();

					}while((!open_res)&&(close_res));	
#else
	while(1){
	open_res=CHECK_OPEN(); 
	close_res=CHECK_CLOSE();
	if((!open_res)&&(close_res)){
	MOTOR_OFF
	 FAIL_LED_OFF
	break;
           }
	}								
#endif
goto test;					
					
			}
	
		
		
}

}



}
#endif

#if 0
void motor_test_run(U8 count)
{
  U8 i;
  Enable_FND
  for(i=0;i<count;i++)
  {
    MOTOR_ON
    OK_LED_ON
    FAIL_LED_OFF
    buzzer_on(100);
    DEV_WaitMS(500000);
    MOTOR_OFF
    FAIL_LED_ON
    OK_LED_OFF
    buzzer_on(100);
    DEV_WaitMS(500000);
  }
}
#endif
