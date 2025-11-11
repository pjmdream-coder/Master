#include <iom128.h>
#include "..\deviceIO.h"
#include "id_check.h"
#include "eeprom_id.h"
#include "..\Display\Lcd.h"
#include "key_lib.h"
#include "..\Display\graphic_frame.h"
#include "..\Voice\Voice_FC10X.h"

unsigned int id_check(unsigned int *key_scan_buf, unsigned int menu)
{
  unsigned int j=0;
  unsigned int result=0;
  unsigned int rom_scan_buf[10] = {0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};
  
  if(menu==1)
  {
    for(j=eeprom_id_start;j<eeprom_id_end;j++)
    {
      idread_ex(j,rom_scan_buf);
      if(key_scan_buf[0]==rom_scan_buf[0] & key_scan_buf[1]==rom_scan_buf[1] & key_scan_buf[2]==rom_scan_buf[2] & key_scan_buf[3]==rom_scan_buf[3] & key_scan_buf[4]==rom_scan_buf[4] & key_scan_buf[5]==rom_scan_buf[5] & key_scan_buf[6]==rom_scan_buf[6] & key_scan_buf[7]==rom_scan_buf[7] & key_scan_buf[8]==rom_scan_buf[8] & key_scan_buf[9]==rom_scan_buf[9])
      { j=eeprom_id_end+1; result=1; }
    }
  }  
  
  if(menu==2)
  {
    for(j=eeprom_mas_start;j<eeprom_mas_end;j++)
    {
      idread_ex(j,rom_scan_buf);
      if(key_scan_buf[0]==rom_scan_buf[0] & key_scan_buf[1]==rom_scan_buf[1] & key_scan_buf[2]==rom_scan_buf[2] & key_scan_buf[3]==rom_scan_buf[3] & key_scan_buf[4]==rom_scan_buf[4] & key_scan_buf[5]==rom_scan_buf[5] & key_scan_buf[6]==rom_scan_buf[6] & key_scan_buf[7]==rom_scan_buf[7] & key_scan_buf[8]==rom_scan_buf[8] & key_scan_buf[9]==rom_scan_buf[9])
      { j=21; result=1; }
    }    
  }
  
  if(menu==4)
  {
    for(j=eeprom_id_start;j<eeprom_id_end;j++)
    {
      idread_ex(j,rom_scan_buf);
      if(key_scan_buf[0]==rom_scan_buf[0] & key_scan_buf[1]==rom_scan_buf[1] & key_scan_buf[2]==rom_scan_buf[2] & key_scan_buf[3]==rom_scan_buf[3] & key_scan_buf[4]==rom_scan_buf[4] & key_scan_buf[5]==rom_scan_buf[5] & key_scan_buf[6]==rom_scan_buf[6] & key_scan_buf[7]==rom_scan_buf[7] & key_scan_buf[8]==rom_scan_buf[8] & key_scan_buf[9]==rom_scan_buf[9])
      { j = j+1000; result=j; }
    }    
  }
  
  if(menu==5)
  {
    for(j=eeprom_tag_start;j<eeprom_tag_end;j++)
    {
      idread_ex(j,rom_scan_buf);
      if(key_scan_buf[0]==rom_scan_buf[0] & key_scan_buf[1]==rom_scan_buf[1] & key_scan_buf[2]==rom_scan_buf[2] & key_scan_buf[3]==rom_scan_buf[3] & key_scan_buf[4]==rom_scan_buf[4] & key_scan_buf[5]==rom_scan_buf[5] & key_scan_buf[6]==rom_scan_buf[6] & key_scan_buf[7]==rom_scan_buf[7] & key_scan_buf[8]==rom_scan_buf[8] & key_scan_buf[9]==rom_scan_buf[9])
      { j = j+1000; result=j; }
    }    
  }
  return result;  
}

unsigned int id_result(unsigned int result, unsigned int menu)
{ 
  if(menu==2)    
  {
    if(result==1)
    {
      display_squre(10,4,"ALLOW     ");        // MASTER ID 통과
      voice_play(7); 
      buzzer_ok();   
      OK_LED_ON
      menu = 4;
    }
    else 
    {
      display_squre(10,4,"RESTRICT  ");       // MASTER ID 실패
      voice_play(8); 
      buzzer_fail(); 
      FAIL_LED_ON
      menu = 0;
    }
  }

  if(menu==3)    
  {
    result = door_control(result);
    
    if(result==1)
    {
      U8 door_error=0;
      timer_cut();
      clear_lcd();                          // 화면 초기화
      open_frame();                         //
      
      door_error = door_open();             // 문 열기
      if(door_error==1)  door_error_alarm();
       
      buzzer_ok();                          // Buzzer로 알려주기
      RF_ON                                 // RF로 문열기
      voice_play(12);                       // 문이 열렸습니다.
    }
    
    if(result==2)
    {
      U8 door_error=0;
      timer_cut();
      clear_lcd();                          // 화면 초기화
      close_frame();                        //      
      door_error = door_close();                       // 문 열기
       if(door_error==1)  door_error_alarm();
      //LOCK1_OPEN_LED_OFF
      //LOCK2_OPEN_LED_OFF
      //buzzer_close();                          // Buzzer로 알려주기
      RF_OFF                                // RF 문 닫기
      voice_play(13);                       // 문이 닫혔습니다.       
    }
    else result=0;
  }  
  
  if(menu==1)
  {
    if(result==1)
    {
      U8 k=0;
      U8 door_error=0;
      
      timer_cut();
      display_squre(10,4,"ALLOW     ");          
      buzzer_ok();                               // Buzzer로 알려주기 
      
      display_squre(10,4,"DOOR OPEN ");       
          
      door_error = door_open();             // 문 열기
      if(door_error==1)  door_error_alarm();
      
      buzzer_ok();       

      OK_LED_ON                                  // LED로 알려주기
      RF_ON                                      // RF로 문열기
      voice_play(12);                            // 문이 열렸습니다.
          //
      k = lock_count_add(k);                     // 문 닫히는 시간 설정      
      for(;k>0;k--)                              // 문 닫히는 시간 보여주기
      { delay_long(3000); lock_count_frame(k); } // 
                                                 //      
      door_error = door_close();
      if(door_error==1)  door_error_alarm();

      RF_OFF                                     // RF 문 닫기
      voice_play(13);                            // 문이 닫혔습니다.       
      display_squre(10,4,"DOOR CLOSE");          //
                                                 //      
      delay_long(15000);                         // 잠시 대기
      POWER_OFF 
    }
    
    else
    {
      voice_play(8);
      buzzer_fail(); 
      FAIL_LED_ON      
      display_squre(10,4,"FAIL      ");
      menu=2;                     
    }
  }  

  if(menu==5)    
  {
    result = fire_control(result);
    menu = result;
  }    
  
  return menu;
}

unsigned int edit_master(unsigned int *key_scan_buf)
{
  unsigned int result=0;
  
  {        
    if(key_scan_buf[3] == 0xff)      // ID 길이 판정 
    { 
      display_squre(10,4,"NEED LONG"); 
      buzzer_fail();
      FAIL_LED_ON
      delay_long(10000);
      display_squre(10,4,"         ");
      result=2;  
    }
    else
    {              
      idwrite_ex(0,key_scan_buf);
      idwrite_ex(1,key_scan_buf);        
      display_squre(10,4,"SAVE MST  ");
      buzzer_ok();
      OK_LED_ON      
      voice_play(1);
      delay_long(12000);
    }
  }
  return result;  
}

void edit_id(unsigned int *key_scan_buf, unsigned int result, unsigned int all_del_mode)
{
  unsigned int i=0;
  unsigned int j=0;
  unsigned int k=0;  
  unsigned int rom_scan_buf[10] = {0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};
  if(all_del_mode==1)
  {
    lcd_gotoxy(10,7); display_str(" ");lcd_byte('~'+2); display_str(":No ");  lcd_gotoxy(70,7); display_str(" ENT:Yes ");
    display_squre(10,4,"DEL All?"); 
    voice_play(5);
    for(i=0;i<1;)
    {
      key_scan_buf[i] = keyscan(k);
      if(key_scan_buf[i] == 12) { i=1; result=1; } // DEL ALL ID OK		  
      if(key_scan_buf[i] == 10) { i=1;           } // DEL ALL ID NO
    }        
    if(result == 1)
    { 
      for(j=eeprom_id_start;j<eeprom_tag_end;j++)
      {
        for(i=0;i<10;i++) { key_scan_buf[i] = 0xff; }
        idwrite_ex(j,key_scan_buf);
      }
      display_squre(99,4,"OK");
      voice_play(6); 
      buzzer_ok();
      OK_LED_ON 
      delay_long(20000);
      display_squre(10,4,"          ");
    }		
    else
    {
      display_squre(99,4,"NO");
      buzzer_fail();
      FAIL_LED_ON
      delay_long(20000);
      display_squre(10,4,"          ");      
    }
  }
  else
  {  
  if(result==1)
  {        
    unsigned int menu = 4;
    result = 0;    
    result = id_check(key_scan_buf,menu);
    if(result>1000)            // 삭제할 id 있음 삭제 실행
    {
      for(i=0;i<10;i++) { rom_scan_buf[i] = 0xff; }            
      idwrite_ex(result-1000,rom_scan_buf);
      display_squre(10,4,"REMOVE ID"); 
      voice_play(2);           
      buzzer_ok();   
      OK_LED_ON
      delay_long(10000);
      display_squre(10,4,"          ");      
    }		
    else                     // 삭제할 id 없음 삭제 취소        
    {
      display_squre(10,4,"INVALID ID"); 
      buzzer_fail();
      FAIL_LED_ON 
      DEV_WaitMS(5000);
      display_squre(10,4,"          ");
    }
  }

//---------------- SAVE MODE ---------------------------------

  if(result==2)              
  {
    result = 0;
    if(key_scan_buf[3] == 0xff)      // ID 길이 판정 
    { 
      display_squre(10,4,"NEED LONG "); 
      buzzer_fail();
      FAIL_LED_ON
      DEV_WaitMS(5000);
      display_squre(10,4,"         ");       
    }
    else                             // ID 길이 판정 통과
    {
      for(j=eeprom_id_start;j<eeprom_id_end;j++)
      { 
        idread_ex(j,rom_scan_buf); 		
	if(rom_scan_buf[0]==0xFF)    // EEPROM의 ID 빈공간 확인 result = 1 : 있음, 0 : 없음 
	{ 
          idwrite_ex(j,key_scan_buf); 		
	  j=eeprom_id_end+1; result=3;            
        }
      }
      if(result==3)
      {
        display_squre(10,4,"SAVE ID   ");
	buzzer_ok();
	OK_LED_ON
	voice_play(1);
	delay_long(12000);
        display_squre(10,4,"          ");
      }
      else
      {
        display_squre(10,4,"FULL MEM  ");
        buzzer_fail();
        FAIL_LED_ON
        delay_long(10000);
        display_squre(10,4,"           ");        
      }
    }
  }
  } 
}

void edit_rfid(unsigned int *key_scan_buf, unsigned int result)
{
  unsigned int i=0;
  unsigned int j;
  unsigned int rom_scan_buf[10] = {0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};
  if(result==1)
  {        
    unsigned int menu = 5;
    result = 0;    
    result = id_check(key_scan_buf,menu);
    if(result>1000)            // 삭제할 id 있음 삭제 실행
    {
      for(i=0;i<10;i++) { rom_scan_buf[i] = 0xff; }            
      idwrite_ex(result-1000,rom_scan_buf);
      display_squre(10,4,"REMOVE ID"); 
      voice_play(2);           
      buzzer_ok();
      OK_LED_ON   
      delay_long(10000);
      display_squre(10,4,"          ");      
    }		
    else                     // 삭제할 id 없음 삭제 취소        
    {
      FAIL_LED_ON
      display_squre(10,4,"INVALID ID"); 
      buzzer_fail();
      FAIL_LED_ON 
      DEV_WaitMS(5000);
      display_squre(10,4,"          ");
    }
  }

//---------------- SAVE MODE ---------------------------------

  if(result==2)              
  {
    result = 0;
    for(j=eeprom_tag_start;j<eeprom_tag_end;j++)
    { 
      idread_ex(j,rom_scan_buf); 		
      if(rom_scan_buf[0]==0xFF)    // EEPROM의 ID 빈공간 확인 result = 1 : 있음, 0 : 없음 
      { 
        idwrite_ex(j,key_scan_buf); 		
        j=21; result=3;            
      }
    }
    if(result==3)
    {
      display_squre(10,4,"SAVE ID   ");
      buzzer_ok();
      OK_LED_ON
      voice_play(1);
      delay_long(12000);
      display_squre(10,4,"          ");
    }
    else
    {
      display_squre(10,4,"FULL MEMORY");
      buzzer_fail();
      FAIL_LED_ON
      delay_long(10000);
      display_squre(10,4,"           ");        
    }
  }
}

unsigned int lock_count_add(unsigned int count)
{
  count=lock_timer0;
  if(PING_Bit3==1) { count = count+lock_timer1; }
  if(PING_Bit4==1) { count = count+lock_timer2; }                                                    
  return count;
}

