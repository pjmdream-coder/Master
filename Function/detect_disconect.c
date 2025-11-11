#include "..\deviceIO.h"
#include "detect_disconect.h"

extern unsigned int door1_state;            // door1 값을 가져옴 1:open 0:close
extern unsigned int door1_master;  

void detect_disconect1()
{
  unsigned int sensing_open=0;              // open 값 저장
  unsigned int sensing_close=0;             // close 값 저장

  sensing_open = PINF_Bit1;
  sensing_close = PINF_Bit2;
  
  if((sensing_open==0) & (sensing_close==0))
  {
    display_squre(10,4,"CHECK DOOR");
    FAIL_LED_ON
    buzzer_fail();                        // | 부저로 알려주기   |              
    voice_play(19);                       // | 단선이 감지되었.. |
    delay_long(10000);   
    display_squre(10,4,"          ");
  }
}

/*
    if(door1_state==0)                        // <close시 체크>------┐
    {                                         // |                   |
      sensing_open = PINF_Bit1;
      delay_long(10);
      sensing_close = PINF_Bit2;              // | close sense 확인  |
      delay_long(10);
      
      if(sensing_open==1)                    // | close가 아님      |
      {                                       // |                   |
        FAIL_LED_ON
        buzzer_fail();                        // | 부저로 알려주기   |              
        voice_play(19);                      // | 단선이 감지되었.. |     
      }                                       // |------  or  -------|
    }                                         // └------------------┘
                                            //
    if(door1_state==1)                        // <open 시 체크>------┐
    {                                         // |                   |
      sensing_open = PINF_Bit1;
      delay_long(10);
      sensing_close = PINF_Bit2;              // | close sense 확인  |
      delay_long(10);
      
      if(sensing_close==1)                     // | close가 아님      |
      {                                       // |                   |
        FAIL_LED_ON                           // | LED로 알리기      |
        buzzer_fail();                        // | 부저로 알려주기   |              
        voice_play(19);                      // | 단선이 감지되었.. |      
      }                                       // |------  or  -------|                                  // | 단선 안됨         |
    }                                         // └------------------┘
    */                                           //

U8 detect_start1(U8 connect_start)
{
  unsigned int sensing_open=0;              // open 값 저장
  unsigned int sensing_close=0;             // close 값 저장

  connect_start=0;
  
  sensing_open = PINF_Bit1;
  delay_long(10);
  sensing_close = PINF_Bit2;              // | close sense 확인  |
  delay_long(10);
      
  if(sensing_close==1)                     // | close가 아님      |
  {                                       // |                   |
    connect_start=1;  
  }
  return connect_start;
}

void door_error_alarm()
{
  U8 i;
  for(i=0;i<3;i++)
  {
    display_squre(10,4,"CHECK DOOR");
    FAIL_LED_ON
    buzzer_fail();                        // | 부저로 알려주기   |              
    voice_play(24);                       // | 단선이 감지되었.. |
    delay_long(15000);
  }
  POWER_OFF 
  delay_long(15000);  
}
