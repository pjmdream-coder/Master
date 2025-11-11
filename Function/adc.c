#include <iom128.h>
#include "..\deviceIO.h"
#include "..\Voice\Voice_FC10X.h"
#include "..\Display\Lcd.h"
#include "adc.h"

void adc_init()
{
  ADMUX  = 0x00;                                         // 00 0 00000 외부 AREF, 우 정렬, 채널 0
  ADCSR  = 0x81;//(1<<ADEN) | (1<<ADPS1) | (1<<ADPS0);          // 1000 0 011 ADC enable, 8분주  
}

void adc_cut()
{
  ADMUX  = 0x00;
  ADCSR  = 0x00;
}

unsigned int adc_start(unsigned int adc_result_1)
{
  unsigned int adc_low_buf;
  unsigned int adc_high_buf;
  U8 i;

  unsigned int sum=0;
  adc_low_buf = ADCL;
  adc_high_buf = ADCH;
  
  adc_result_1 = 0;
 
  for(i=0;i<32;i++)
  {
    ADCSR |= 0x40;			// ADSC = 1 , 변환시작6
    delay_long(5);
    sum += (adc_low_buf + (adc_high_buf*256));
  }
  sum = sum/32;
  adc_result_1 = sum*7/10;
  return adc_result_1;
}

void adc_display(unsigned int adc_result)
{
  lcd_gotoxy(99,5);
  lcd_byte((adc_result/1000)+'0');
  lcd_byte((adc_result%1000)/100+'0');
  lcd_byte('.');                 
  lcd_byte((adc_result%1000)%100+'0');
  lcd_byte(((adc_result%1000)/100)%10+'0');
  lcd_byte('V');        
}

U8 adc_warning_display(unsigned int adc_result)
{
  unsigned int adc_remain_display=0;
  if(adc_result<ref_v)
  {  
    display_squre(10,4,"BATTERY  ");
    voice_play(0); 
    buzzer_fail();
    FAIL_LED_ON 
    delay_long(10000);    
    display_squre(10,4,"       ");
    adc_remain_display =1;
  }
  return adc_remain_display;
}

void adc_warning_display2(unsigned int adc_result)
{
  lcd_gotoxy(70,2);
  lcd_byte('B');
  lcd_byte('A');
  lcd_byte('T');
  lcd_byte(':');
  lcd_byte('0'+adc_result/100);
  lcd_byte('.');
  lcd_byte('0'+(adc_result%100)/10);
  lcd_byte('0'+(adc_result%100)%10);  
  lcd_byte('V');
}


