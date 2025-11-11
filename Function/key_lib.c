#include <iom128.h>
#include "key_lib.h"
#include "..\deviceIO.h"
#include "..\Display\Lcd.h"

unsigned int keyscan(unsigned int key_buf)
{      
  unsigned char i=0x00;
  unsigned char in=0x00;
  unsigned char temp_key=0x00;              
    
  key_buf=0xdd; 
    
  for(i=0;i<0x04;i++)
  {
     DDRA=0xff;    //all out
     PORTA=1<<i;   //switch 값 출력
     delay_long(1);
       
     DDRA=0x8f;    //Port C7~C4(In) C3~C0(Out)
     delay_long(1);
     in = PINA&0x70;       
     delay_long(1);
            
     if(in != 0x00)
     {
        in |= 1<<i;
        DDRA = 0xFF;
        PORTA = 0x7f;
        temp_key|=in;           
        delay_long(1);
     }     
  }    

  in = temp_key;  

  switch(in)
  {
    case  sw1 : key_buf=1;   break;                    
    case  sw2 : key_buf=2;   break;
    case  sw3 : key_buf=3;   break;
    case  sw4 : key_buf=4;   break;
    case  sw5 : key_buf=5;   break;
    case  sw6 : key_buf=6;   break;
    case  sw7 : key_buf=7;   break;
    case  sw8 : key_buf=8;   break;
    case  sw9 : key_buf=9;   break;
    case sw10 : key_buf=10;  break;
    case sw11 : key_buf=0;   break;
    case sw12 : key_buf=12;  break;
    case sw13 : key_buf=13;  break;                
    default   :              break;         
  }
  return key_buf;
}

void keynone()
{
  unsigned int j=0;
  unsigned int k=0;
  for(j=0;j<20;) j = keyscan(k);
}

void keynone2()
{
  unsigned int j;
  unsigned int k;
  for(j=0;j<20;)
  {
    j = keyscan(k);
    if(j == 13) { j=30; }
  }    
}

unsigned int keyprocess(unsigned int key, unsigned int count,unsigned int menu)
{  
  extern unsigned int time_count;
  unsigned int i = 0;
  unsigned int j = 0;
  unsigned int k = 0;  
  
  i = count;
  
  if(key == 13) // 메뉴 모드 접근 
  { i = 14; buzzer_key(); }        
        
  if(key == 12) // 번호 입력 끝
  {
    i = i+20;
    delay_long(1);
    j = keyscan(k);
    if(j == 13) { i = 14; buzzer_key(); }
  }
        
  if(key == 10) // 번호 하나 지우기
  {
    if(i==0) {     delay_long(1); j = keyscan(k);
    if(j == 13) { i = 14; buzzer_key(); } i=15; buzzer_key(); }
    j = keyscan(k);	
    if(j == 13) { i = 14; buzzer_key(); }
    if(i==1)
    { 
      display_squre((i-1)*11+10,4," ");
      i=0;
      buzzer_key();
      DEV_WaitMS(20);
      j = keyscan(k);	
      if(j == 13) { i = 14; }      
    }
    if(i>1 & i<14)
    {
      display_squre((i-1)*11+10,4," ");
      i=i-1;
      buzzer_key();
      DEV_WaitMS(20);
      j = keyscan(k);	
      if(j == 13) { i = 14; }
      keynone();
    }
  }          
       
  if(key < 10)       // 번호 입력
  {         
     if(i>0) { display_squre((i-1)*11+10,4,"*"); } 
     lcd_squre(i*11+10,4,'0'+key); 
     Fnd_ON(key);
     buzzer_key();
     keynone();
     i++;
     DEV_WaitMS(20);
     time_count=0;
  }
  return i;
}

unsigned int key_menu(unsigned int j, unsigned int menu_select)
{
  extern unsigned int time_count;
  if(j==2)  { buzzer_key(); time_count=0; if(menu_select>0) { menu_select = menu_select -1; }  else { menu_select=8;} keynone(); }
  if(j==8)  { buzzer_key(); time_count=0; if(8>menu_select) { menu_select = menu_select +1; } else { menu_select=0;  } keynone(); }
  if(j==12) { buzzer_key(); menu_select = menu_select+30;}
  if(j==10) { buzzer_key(); menu_select = 20;}
  return menu_select;
}
