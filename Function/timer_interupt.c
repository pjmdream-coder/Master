#include <iom128.h>
#include "..\deviceIO.h"
#include "timer_interupt.h"
#include "id_check.h"
#include "..\Display\Lcd.h"
#include "..\Display\graphic_frame.h"

#include "..\Voice\Voice_FC10X.h"

 unsigned int time_over=0;
 unsigned int time_count=0;

void timer_init()
{
  TCCR0 |= (1 << 2) | (0 << 1) | (1 << 0);   // 00 00 01 01  : 일반 모드, clk/1024 = 8k Hz = 0.000122
  TCNT0 = 0x00;                                       // 0xff - 0x1B = 0x1B = 228    // 255 - 228 = 27 * 3ms = 15ms
  
  TIMSK = 0x00;        // 00 00 00 00
  SREG |= 0x80;        // 인터럽트 전체 허용
}

void timer_cut()
{
  TCNT0 = 0x00;                                       // 0xff - 0x1B = 0x1B = 228    // 255 - 228 = 27 * 3ms = 15ms
  
  TIMSK = 0x00;        // 00 00 00 00
  SREG |= 0x80;        // 인터럽트 전체 허용
}

void timer0_start()
{
  TCNT0 = 0x00;
  TIMSK = 0x01;
  
  time_count = 0;
  time_over = 0;
}


//-------------------------------------------//
//       TIMER 0 : KEY LED & TIME OVER       //
//-------------------------------------------//
#pragma vector=TIMER0_OVF_vect               //
__interrupt void TIMER0_OVF_interrupt(void)  //
{                                            //
  extern unsigned int time_over_setting;
  unsigned int time_over_setting_buf=0;
  time_over_setting_buf=time_over_setting;  

  TCNT0 = 0x00;                          // 15msec
  time_count = time_count + 1;               // 
  key_light_ON                               // KEY LED 켜짐
                                             //  
  if(time_count>400) { key_light_OFF }       // KEY LED 꺼짐   
  if(time_count>time_over_setting)            // 12sec
  {                                          //
    time_over=1;                             // 시간 초과 알림
    time_count=0;                            // 카운트 초기화
    TIMSK = 0;                  // 타이머 꺼짐
  }                                          //                                             //
}                                            //
//-------------------------------------------//

//-------------------------------------------//
//       TIMER 1 :                           //
//-------------------------------------------//
#pragma vector=TIMER1_OVF_vect               //
__interrupt void TIMER1_OVF_interrupt(void)  //
{                                            //
                                             //
}                                            //
//-------------------------------------------//

//-------------------------------------------//
//       TIMER 2 :                           //
//-------------------------------------------//
#pragma vector=TIMER2_OVF_vect               //
__interrupt void TIMER2_OVF_interrupt(void)  //
{                                            //
}                                            //
//-------------------------------------------//

//-------------------------------------------//
//       TIMER 3 :                           //
//-------------------------------------------//
#pragma vector=TIMER3_OVF_vect               //
__interrupt void TIMER3_OVF_interrupt(void)  //
{                                            //
                                             //
}                                            //
//-------------------------------------------//

void ex_int_init(void)
{
  EIMSK = 0x20;           // 00 10 00 00;   인터럽트 5번 검출
  EICRA = 0x00;           // 00 00 00 00;
  EICRB = 0x00;           // 00 00 00 00;   Low-level 검출
  SREG |= 0x80;           // 인터럽트 전체 허용
}


//-------------------------------------------//
//            INT 5 : 외부 스위치            //
//-------------------------------------------//
#pragma vector=INT5_vect                     //
__interrupt void INT5E(void)                 //
{                                            //
  U8 k=0;                                    // 문 닫힘 시간 카운터
  U8 door_error=0; 
  unsigned int adc_result_buf=0;
  clear_lcd();                               // 화면 초기화
  open_frame();                              //
  
  adc_result_buf = adc_start(adc_result_buf);// ADC 체크
  adc_result_buf = adc_start(adc_result_buf);// ADC 체크
  delay_long(3);
  adc_warning_display(adc_result_buf);       // 일정값 이하면 위험 알림
  
  //detect_disconect1();
  open_frame();                              //
  Switch1_OFF 
  
  door_error = door_open();
  
  if(door_error==1) door_error_alarm();
  
                                //  
  buzzer_ok();                               // Buzzer로 알려주기
  OK_LED_ON                                  // LED로 알려주기
  RF_ON                                      // RF로 문열기
  voice_play(12);                            // 문이 열렸습니다.
  k = lock_count_add(k);                     // 문 닫히는 시간 설정      
  for(;k>0;k--)                              // 문 닫히는 시간 보여주기
  { delay_long(3000); lock_count_frame(k); } // 
  
  door_error = door_close();
  if(door_error==1)  door_error_alarm();
  
  OK_LED_OFF                                 // LED로 알려주기
  RF_OFF                                     // RF 문 닫기
  voice_play(13);                            // 문이 닫혔습니다.       
  display_squre(10,4,"DOOR CLOSE");          //    
  delay_long(15000);                         // 잠시 대기
  clear_lcd();                               //
  POWER_OFF
  delay_long(15000);                         // 잠시 대기  
}                                            //
                                             //
///////////////////////////////////////////////                                             


