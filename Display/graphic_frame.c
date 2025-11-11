#include "..\deviceIO.h"
#include "Lcd.h"
#include "graphic_frame.h"
#include "..\Function\key_lib.h"
#include "..\Function\eeprom_id.h"

extern unsigned int version_set;

void box_frame()
{
  unsigned int i=0;
  lcd_gotoxy(0,0);
  for(i=1;i<27;i++) { lcd_graphic('~'+31); } 
  for(i=1;i<7;i++)  { lcd_gotoxy(0,i);  lcd_graphic('~'+32); lcd_gotoxy(125,i); lcd_graphic('~'+32); }
  lcd_gotoxy(0,7);  lcd_graphic('~'+33);
  for(i=1;i<25;i++) { lcd_graphic('~'+34); }
  lcd_gotoxy(123,7);  lcd_graphic('~'+35);
  lcd_gotoxy(10,7); display_str(" ");lcd_byte('~'+2);lcd_byte(' ');  lcd_gotoxy(90,7); display_str(" ENT ");    
}

void box_frame2()
{
  unsigned int i=0;
  lcd_gotoxy(0,0);
  for(i=1;i<27;i++) { lcd_graphic('~'+31); } 
  for(i=1;i<7;i++)  { lcd_gotoxy(0,i);  lcd_graphic('~'+32); lcd_gotoxy(125,i); lcd_graphic('~'+32); }
  lcd_gotoxy(0,7);  lcd_graphic('~'+33);
  for(i=1;i<25;i++) { lcd_graphic('~'+34); }
  lcd_gotoxy(123,7);  lcd_graphic('~'+35);
}

void box_frame3()
{
  unsigned int i=0;
  lcd_gotoxy(0,0);
  for(i=1;i<27;i++) { lcd_graphic('~'+31); } 
  for(i=1;i<7;i++)  { lcd_gotoxy(0,i);  lcd_graphic('~'+32); lcd_gotoxy(125,i); lcd_graphic('~'+32); }
  lcd_gotoxy(0,7);  lcd_graphic('~'+33);
  for(i=1;i<25;i++) { lcd_graphic('~'+34); }
  lcd_gotoxy(123,7);  lcd_graphic('~'+35);
  lcd_gotoxy(10,7); display_str(" ");lcd_byte('~'+2); display_str(" "); lcd_gotoxy(90,7); display_str(" ENT ");  
}

void box_frame4()     // FIRE SET °ú BATTERY Àü¿ë BOX                             
{
  unsigned int i=0;
  lcd_gotoxy(0,0);
  for(i=1;i<27;i++) { lcd_graphic('~'+31); } 
  for(i=1;i<7;i++)  { lcd_gotoxy(0,i);  lcd_graphic('~'+32); lcd_gotoxy(125,i); lcd_graphic('~'+32); }
  lcd_gotoxy(0,7);  lcd_graphic('~'+33);
  for(i=1;i<25;i++) { lcd_graphic('~'+34); }
  lcd_gotoxy(123,7);  lcd_graphic('~'+35);
  lcd_gotoxy(10,7); display_str(" ");lcd_byte('~'+2); display_str(" ");  
}

void password_frame()
{
  clear_lcd();
  box_frame();  
  display_squre(8,0," PASSWORD ");
}

void masterpassword_frame()
{
  clear_lcd();
  box_frame();  
  display_squre(20,0," MASTER ");
}

void menu_frame()
{
  clear_lcd();
  lcd_gotoxy(1,0);  display_graphicstr("^-----------------------"); lcd_gotoxy(118,0); lcd_graphic('~'+3); lcd_graphic('~'+4);
  lcd_gotoxy(1,1);  display_graphicstr("|"); lcd_gotoxy(118,1); lcd_graphic('~'+5); lcd_graphic('~'+6);
  lcd_gotoxy(1,2);  display_graphicstr("|"); lcd_gotoxy(118,2); lcd_graphic('~'+7); lcd_graphic('~'+8);
  lcd_gotoxy(1,3);  display_graphicstr("|"); lcd_gotoxy(118,3); lcd_graphic('~'+7); lcd_graphic('~'+8);
  lcd_gotoxy(1,4);  display_graphicstr("|"); lcd_gotoxy(118,4); lcd_graphic('~'+7); lcd_graphic('~'+8);
  lcd_gotoxy(1,5);  display_graphicstr("|"); lcd_gotoxy(118,5); lcd_graphic('~'+7); lcd_graphic('~'+8);   
  lcd_gotoxy(1,6);  display_graphicstr("|"); lcd_gotoxy(118,6); lcd_graphic('~'+9); lcd_graphic('~'+10);   
  lcd_gotoxy(1,7);  display_graphicstr("#-----------------------"); lcd_gotoxy(118,7); lcd_graphic('~'+11); lcd_graphic('~'+12);        
  lcd_gotoxy(10,7); display_str(" ");lcd_byte('~'+2); display_str(" "); lcd_gotoxy(90,7); display_str(" ENT ");
}

void window_frame(unsigned int iden)
{
  if((iden%3)==0)
  {
    lcd_gotoxy(100,1); lcd_graphic('~'+15); lcd_graphic('~'+16); 
    lcd_gotoxy(100,2); lcd_graphic('~'+17); lcd_graphic('~'+18);       
    lcd_gotoxy(100,3); lcd_graphic(' ');    lcd_graphic(' ');
    lcd_gotoxy(100,4); lcd_graphic(' ');    lcd_graphic(' ');
    lcd_gotoxy(100,5); lcd_graphic(' ');    lcd_graphic(' ');
    lcd_gotoxy(100,6); lcd_graphic(' ');    lcd_graphic(' ');
  }
  if((iden%3)==1)
  {
    lcd_gotoxy(100,1); lcd_graphic(' ');    lcd_graphic(' ');
    lcd_gotoxy(100,2); lcd_graphic(' ');    lcd_graphic(' ');          
    lcd_gotoxy(100,3); lcd_graphic('~'+15); lcd_graphic('~'+16); 
    lcd_gotoxy(100,4); lcd_graphic('~'+17); lcd_graphic('~'+18);       
    lcd_gotoxy(100,5); lcd_graphic(' ');    lcd_graphic(' ');
    lcd_gotoxy(100,6); lcd_graphic(' ');    lcd_graphic(' ');                    
  }
  if((iden%3)==2)
  {
    lcd_gotoxy(100,1); lcd_graphic(' ');    lcd_graphic(' ');
    lcd_gotoxy(100,2); lcd_graphic(' ');    lcd_graphic(' ');          
    lcd_gotoxy(100,3); lcd_graphic(' ');    lcd_graphic(' ');
    lcd_gotoxy(100,4); lcd_graphic(' ');    lcd_graphic(' ');                              
    lcd_gotoxy(100,5); lcd_graphic('~'+15); lcd_graphic('~'+16); 
    lcd_gotoxy(100,6); lcd_graphic('~'+17); lcd_graphic('~'+18);       
  }                        
  if((iden/3)==0)
  {
    display_squre(8,1,"MST EDIT");      
    display_squre(8,3,"ID  EDIT"); 
    display_squre(8,5,"TAG EDIT");
    lcd_gotoxy(118,2); lcd_graphic('~'+13); lcd_graphic('~'+14);
    lcd_gotoxy(118,3); lcd_graphic('~'+7); lcd_graphic('~'+8);
    lcd_gotoxy(118,4); lcd_graphic('~'+7); lcd_graphic('~'+8);
    lcd_gotoxy(118,5); lcd_graphic('~'+7); lcd_graphic('~'+8);
  }                                
  if((iden/3)==1)
  {
    display_squre(8,1,"ID SRCH ");      
    display_squre(8,3,"VERSION "); 
    display_squre(8,5,"BATTERY ");
    lcd_gotoxy(118,2); lcd_graphic('~'+7); lcd_graphic('~'+8);          
    lcd_gotoxy(118,3); lcd_graphic('~'+13); lcd_graphic('~'+14);
    lcd_gotoxy(118,4); lcd_graphic('~'+7); lcd_graphic('~'+8);
    lcd_gotoxy(118,5); lcd_graphic('~'+7); lcd_graphic('~'+8);          
  }
  if((iden/3)==2)
  {
    display_squre(8,1,"CREDITS ");      
    display_squre(8,3,"TIMERSET"); 
    display_squre(8,5,"VOICESET");                    
    lcd_gotoxy(118,2); lcd_graphic('~'+7); lcd_graphic('~'+8);
    lcd_gotoxy(118,3); lcd_graphic('~'+7); lcd_graphic('~'+8);          
    lcd_gotoxy(118,4); lcd_graphic('~'+13); lcd_graphic('~'+14);
    lcd_gotoxy(118,5); lcd_graphic('~'+7); lcd_graphic('~'+8);          
  }
  if((iden/3)==3)
  {
    display_squre(8,1,"DOOR SLT");      
    display_squre(8,3,"        "); 
    display_squre(8,5,"        ");                  
    lcd_gotoxy(118,2); lcd_graphic('~'+7); lcd_graphic('~'+8);
    lcd_gotoxy(118,3); lcd_graphic('~'+7); lcd_graphic('~'+8);
    lcd_gotoxy(118,4); lcd_graphic('~'+7); lcd_graphic('~'+8);
    lcd_gotoxy(118,5); lcd_graphic('~'+13); lcd_graphic('~'+14);
  }    
}


void idsearch_frame1()
{
  menu_frame();
  display_squre(12,0," ID SRCH ");  
  lcd_gotoxy(1,7);  display_graphicstr("#-----------------------"); lcd_gotoxy(118,7); lcd_graphic('~'+11); lcd_graphic('~'+12);             
  lcd_gotoxy(10,7); display_str(" ");lcd_byte('~'+2); display_str(" ");         
}


void idsearch_frame2(unsigned int page,unsigned int l)
{
  unsigned int i=0;
  unsigned int j=0;
  unsigned int k=0;
  unsigned int rom_scan_buf[10] = {0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};
  
  if((page/3)==0)
  {            
    for(i=(l*15);i<(14+l*14);i++)
    {
      idread_ex(i,rom_scan_buf);
      if(rom_scan_buf[0] != 0xff) { j = j+1; }
      if(rom_scan_buf[0] == 0x0c) { k = k+1; }
    }            
    j = j-k;            
    i=0;            
    lcd_gotoxy(7,2); display_str("                  ");
    lcd_gotoxy(7,3); display_str("ID = "); lcd_byte((j/10)+'0'); lcd_byte((j%10)+'0'); display_str("  TAG = "); lcd_byte((k/10)+'0'); lcd_byte((k%10)+'0');
    lcd_gotoxy(7,4); display_str("EMPTY = "); lcd_byte((15-j-k)/10+'0'); lcd_byte((15-j-k)%10+'0');display_str("        ");
    lcd_gotoxy(7,5); display_str("PAGE = "); lcd_byte('0'+l/10); lcd_byte('0'+l%10);display_str("         ");
    lcd_gotoxy(7,6); display_str("                  ");
            
    lcd_gotoxy(118,2); lcd_graphic('~'+13); lcd_graphic('~'+14);
    lcd_gotoxy(118,3); lcd_graphic('~'+7); lcd_graphic('~'+8);
    lcd_gotoxy(118,4); lcd_graphic('~'+7); lcd_graphic('~'+8);
    lcd_gotoxy(118,5); lcd_graphic('~'+7); lcd_graphic('~'+8);
  }                                
  if((page/3)==1)
  {
    lcd_gotoxy(7,2); idread_ex((0+l*15),rom_scan_buf); lcd_byte('0'+(l*15)/100); lcd_byte('0'+((l*15)%100)/10); lcd_byte('0'+((l*15)%100)%10); display_str(" : "); for(j=0;j<10;j++) { lcd_byte('0'+rom_scan_buf[j]); } display_str("  "); 
    lcd_gotoxy(7,3); idread_ex((1+l*15),rom_scan_buf); lcd_byte('0'+(1+(l*15))/100); lcd_byte('0'+((1+(l*15))%100)/10); lcd_byte('0'+((1+(l*15))%100)%10); display_str(" : "); for(j=0;j<10;j++) { lcd_byte('0'+rom_scan_buf[j]); } display_str("  "); 
    lcd_gotoxy(7,4); idread_ex((2+l*15),rom_scan_buf); lcd_byte('0'+(2+(l*15))/100); lcd_byte('0'+((2+(l*15))%100)/10); lcd_byte('0'+((2+(l*15))%100)%10); display_str(" : "); for(j=0;j<10;j++) { lcd_byte('0'+rom_scan_buf[j]); } display_str("  "); 
    lcd_gotoxy(7,5); idread_ex((3+l*15),rom_scan_buf); lcd_byte('0'+(3+(l*15))/100); lcd_byte('0'+((3+(l*15))%100)/10); lcd_byte('0'+((3+(l*15))%100)%10); display_str(" : "); for(j=0;j<10;j++) { lcd_byte('0'+rom_scan_buf[j]); } display_str("  "); 
    lcd_gotoxy(7,6); idread_ex((4+l*15),rom_scan_buf); lcd_byte('0'+(4+(l*15))/100); lcd_byte('0'+((4+(l*15))%100)/10); lcd_byte('0'+((4+(l*15))%100)%10); display_str(" : "); for(j=0;j<10;j++) { lcd_byte('0'+rom_scan_buf[j]); } display_str("  "); 
            
    lcd_gotoxy(118,2); lcd_graphic('~'+7); lcd_graphic('~'+8);          
    lcd_gotoxy(118,3); lcd_graphic('~'+13); lcd_graphic('~'+14);
    lcd_gotoxy(118,4); lcd_graphic('~'+7); lcd_graphic('~'+8);
    lcd_gotoxy(118,5); lcd_graphic('~'+7); lcd_graphic('~'+8);          
  }
  if((page/3)==2)
  {
    lcd_gotoxy(7,2); idread_ex((5+l*15),rom_scan_buf); lcd_byte('0'+(5+(l*15))/100); lcd_byte('0'+((5+(l*15))%100)/10); lcd_byte('0'+((5+(l*15))%100)%10); display_str(" : "); for(j=0;j<10;j++) { lcd_byte('0'+rom_scan_buf[j]); } display_str("  "); 
    lcd_gotoxy(7,3); idread_ex((6+l*15),rom_scan_buf); lcd_byte('0'+(6+(l*15))/100); lcd_byte('0'+((6+(l*15))%100)/10); lcd_byte('0'+((6+(l*15))%100)%10); display_str(" : "); for(j=0;j<10;j++) { lcd_byte('0'+rom_scan_buf[j]); } display_str("  "); 
    lcd_gotoxy(7,4); idread_ex((7+l*15),rom_scan_buf); lcd_byte('0'+(7+(l*15))/100); lcd_byte('0'+((7+(l*15))%100)/10); lcd_byte('0'+((7+(l*15))%100)%10); display_str(" : "); for(j=0;j<10;j++) { lcd_byte('0'+rom_scan_buf[j]); } display_str("  "); 
    lcd_gotoxy(7,5); idread_ex((8+l*15),rom_scan_buf); lcd_byte('0'+(8+(l*15))/100); lcd_byte('0'+((8+(l*15))%100)/10); lcd_byte('0'+((8+(l*15))%100)%10); display_str(" : "); for(j=0;j<10;j++) { lcd_byte('0'+rom_scan_buf[j]); } display_str("  "); 
    lcd_gotoxy(7,6); idread_ex((9+l*15),rom_scan_buf); lcd_byte('0'+(9+(l*15))/100); lcd_byte('0'+((9+(l*15))%100)/10); lcd_byte('0'+((9+(l*15))%100)%10); display_str(" : "); for(j=0;j<10;j++) { lcd_byte('0'+rom_scan_buf[j]); } display_str("  "); 
                      
    lcd_gotoxy(118,2); lcd_graphic('~'+7); lcd_graphic('~'+8);
    lcd_gotoxy(118,3); lcd_graphic('~'+7); lcd_graphic('~'+8);          
    lcd_gotoxy(118,4); lcd_graphic('~'+13); lcd_graphic('~'+14);
    lcd_gotoxy(118,5); lcd_graphic('~'+7); lcd_graphic('~'+8);          
  }
  if((page/3)==3)
  {
    lcd_gotoxy(7,2); idread_ex((10+l*15),rom_scan_buf); lcd_byte('0'+(10+(l*15))/100); lcd_byte('0'+((10+(l*15))%100)/10); lcd_byte('0'+((10+(l*15))%100)%10); display_str(" : "); for(j=0;j<10;j++) { lcd_byte('0'+rom_scan_buf[j]); } display_str("  "); 
    lcd_gotoxy(7,3); idread_ex((11+l*15),rom_scan_buf); lcd_byte('0'+(11+(l*15))/100); lcd_byte('0'+((11+(l*15))%100)/10); lcd_byte('0'+((11+(l*15))%100)%10); display_str(" : "); for(j=0;j<10;j++) { lcd_byte('0'+rom_scan_buf[j]); } display_str("  "); 
    lcd_gotoxy(7,4); idread_ex((12+l*15),rom_scan_buf); lcd_byte('0'+(12+(l*15))/100); lcd_byte('0'+((12+(l*15))%100)/10); lcd_byte('0'+((12+(l*15))%100)%10); display_str(" : "); for(j=0;j<10;j++) { lcd_byte('0'+rom_scan_buf[j]); } display_str("  "); 
    lcd_gotoxy(7,5); idread_ex((13+l*15),rom_scan_buf); lcd_byte('0'+(13+(l*15))/100); lcd_byte('0'+((13+(l*15))%100)/10); lcd_byte('0'+((13+(l*15))%100)%10); display_str(" : "); for(j=0;j<10;j++) { lcd_byte('0'+rom_scan_buf[j]); } display_str("  "); 
    lcd_gotoxy(7,6); idread_ex((14+l*15),rom_scan_buf); lcd_byte('0'+(14+(l*15))/100); lcd_byte('0'+((14+(l*15))%100)/10); lcd_byte('0'+((14+(l*15))%100)%10); display_str(" : "); for(j=0;j<10;j++) { lcd_byte('0'+rom_scan_buf[j]); } display_str("  "); 
          
    lcd_gotoxy(118,2); lcd_graphic('~'+7); lcd_graphic('~'+8);
    lcd_gotoxy(118,3); lcd_graphic('~'+7); lcd_graphic('~'+8);
    lcd_gotoxy(118,4); lcd_graphic('~'+7); lcd_graphic('~'+8);
    lcd_gotoxy(118,5); lcd_graphic('~'+13); lcd_graphic('~'+14);
  }  
}

void version_frame1()
{
  box_frame();
  display_squre(15,0," VERSION ");
  lcd_gotoxy(10,7); display_str(" ");lcd_byte('~'+2); display_str(" "); lcd_gotoxy(90,7); display_str(" ENT ");  
}

void version_frame2(unsigned int version)
{
  if(version==100) { lcd_gotoxy(10,6); display_str("WIRELESS"); }
  if(version==101) { lcd_gotoxy(10,6); display_str("WIRE    "); }
  lcd_squre(10,4,'V');                    
  lcd_squre(20,4,version/100+'0');
  lcd_squre(31,4,'.');
  lcd_squre(42,4,(version%100)/10+'0');
  lcd_squre(53,4,(version%100)%10+'0');  
}

unsigned int version_frame3(unsigned int i)
{
  display_squre(10,4,"SAVE OK  ");
  DEV_WaitMS(50000);
  keynone();
  i=2;
  return i;
}

void battery_frame1()
{
  box_frame4();
  display_squre(15,0," BATTERY ");
}

void battery_frame2(unsigned int adc_result)
{
  adc_result = adc_result;
  lcd_squre(10,4,adc_result/1000+'0');
  lcd_squre(21,4,(adc_result%1000)/100+'0');
  lcd_squre(32,4,'.');
  lcd_squre(43,4,((adc_result%1000)%100)/10+'0');
  lcd_squre(54,4,((adc_result%1000)%100)%10+'0');          
  lcd_squre(65,4,'V');          
          
  if(adc_result>bettery_high)
  {
    lcd_gotoxy(80,4); lcd_graphic('~'+23); lcd_graphic('~'+25); lcd_graphic('~'+25); lcd_graphic('~'+25); lcd_graphic('~'+27);       
    lcd_gotoxy(80,5); lcd_graphic('~'+24); lcd_graphic('~'+26); lcd_graphic('~'+26); lcd_graphic('~'+26); lcd_graphic('~'+28);        
  }
          
  if(adc_result>bettery_middle & adc_result <bettery_high)
  {
    lcd_gotoxy(80,4); lcd_graphic('~'+23); lcd_graphic('~'+25); lcd_graphic('~'+25); lcd_graphic('~'+29); lcd_graphic('~'+27);       
    lcd_gotoxy(80,5); lcd_graphic('~'+24); lcd_graphic('~'+26); lcd_graphic('~'+26); lcd_graphic('~'+30); lcd_graphic('~'+28);        
  }          

  if(adc_result>bettery_low & adc_result <bettery_middle)
  {
    lcd_gotoxy(80,4); lcd_graphic('~'+23); lcd_graphic('~'+25); lcd_graphic('~'+29); lcd_graphic('~'+29); lcd_graphic('~'+27);       
    lcd_gotoxy(80,5); lcd_graphic('~'+24); lcd_graphic('~'+26); lcd_graphic('~'+30); lcd_graphic('~'+30); lcd_graphic('~'+28);        
  }          
          
  if(adc_result<bettery_low)
  {
     lcd_gotoxy(80,4); lcd_graphic('~'+23); lcd_graphic('~'+29); lcd_graphic('~'+29); lcd_graphic('~'+29); lcd_graphic('~'+27);       
     lcd_gotoxy(80,5); lcd_graphic('~'+24); lcd_graphic('~'+30); lcd_graphic('~'+30); lcd_graphic('~'+30); lcd_graphic('~'+28);        
  }  
}


void credits_frame()
{
  box_frame4();
  display_squre(15,0," CREDIT ");
  lcd_gotoxy(7,3); display_str("SAEHAN HITEC");
  lcd_gotoxy(7,4); display_str("TEL : 02-529-7205~6");
  lcd_gotoxy(7,5); display_str("FAX : 02-529-7204");
  lcd_gotoxy(7,6); display_str("www.saehanhitec.com");        
}

void edit_master_frame()
{
  box_frame();
  display_squre(10,0," MST EDIT ");
}


void edit_id_frame()
{
  box_frame();
  display_squre(10,0," ID  EDIT ");
}


unsigned int edit_id_frame2(unsigned int result)
{
  unsigned int i=0;
  unsigned int j=0; 
  unsigned int k=0;
  
  display_squre(10,4,"DEL  SAVE ");
  lcd_gotoxy(42,4); lcd_graphic('~'+15); lcd_graphic('~'+16); 
  lcd_gotoxy(42,5); lcd_graphic('~'+17); lcd_graphic('~'+18);                    
  result=1;
                
  for(i=0;i<1;)
  {
    j = keyscan(k);
    if(j==4)
    {
      display_squre(10,4,"DEL  SAVE ");
      lcd_gotoxy(42,4); lcd_graphic('~'+15); lcd_graphic('~'+16); 
      lcd_gotoxy(42,5); lcd_graphic('~'+17); lcd_graphic('~'+18);            
      keynone();
      result=1;
    }
    if(j==6)
    {
      display_squre(10,4,"DEL  SAVE ");
      lcd_gotoxy(110,4); lcd_graphic('~'+15); lcd_graphic('~'+16); 
      lcd_gotoxy(110,5); lcd_graphic('~'+17); lcd_graphic('~'+18);            
      keynone();
      result=2;
    }
    if(j==12) { i=2; keynone(); }
    if(j==10) { i=2; keynone(); display_squre(10,4,"          ");  result=0; }
  }
  return result;
}


void edit_tag_frame()
{
  box_frame3();
  display_squre(10,0," TAG EDIT ");  
  display_squre(10,4,"WAITING..");
}

unsigned edit_tag_frame2(unsigned int result)
{
  unsigned int i=0;
  unsigned int j=0; 
  unsigned int k=0;
  
  display_squre(10,4,"DEL  SAVE ");
  lcd_gotoxy(42,4); lcd_graphic('~'+15); lcd_graphic('~'+16); 
  lcd_gotoxy(42,5); lcd_graphic('~'+17); lcd_graphic('~'+18);                    
  result=1;
                
  for(i=0;i<1;)
  {
    j = keyscan(k);
    if(j==4)
    {
      display_squre(10,4,"DEL  SAVE ");
      lcd_gotoxy(42,4); lcd_graphic('~'+15); lcd_graphic('~'+16); 
      lcd_gotoxy(42,5); lcd_graphic('~'+17); lcd_graphic('~'+18);            
      keynone();
      result=1;
    }
    if(j==6)
    {
      display_squre(10,4,"DEL  SAVE ");
      lcd_gotoxy(110,4); lcd_graphic('~'+15); lcd_graphic('~'+16); 
      lcd_gotoxy(110,5); lcd_graphic('~'+17); lcd_graphic('~'+18);            
      keynone();
      result=2;
    }
    if(j==12) { i=2; keynone(); }
    if(j==10) { i=2; keynone(); display_squre(10,4,"          "); 
    result=0;
    }
  }
  return result;
}

void timer_set_frame()
{
  box_frame3();
  display_squre(20,0,"TIME SET");    
}

void fire_set_frame()
{
  box_frame4();
  display_squre(10,0," FIRE SET ");
}


void open_frame()
{
  box_frame2();  
  display_squre(10,4,"DOOR OPEN");  
}

void close_frame()
{
  box_frame2();  
  display_squre(10,4,"DOOR CLOSE");  
}


void lock_count_frame(unsigned int k)
{
  lcd_gotoxy(110,4); lcd_graphic('0'+k/10);
  lcd_gotoxy(115,4); lcd_graphic('0'+k%10);  
}


unsigned int door_control(unsigned int result)
{
  unsigned int i=0;
  unsigned int j=0; 
  unsigned int k=0;
  
  display_squre(10,4,"OPEN  ");
  display_squre(68,4,"LOCK ");
  lcd_gotoxy(54,4); lcd_graphic('~'+15); lcd_graphic('~'+16); 
  lcd_gotoxy(54,5); lcd_graphic('~'+17); lcd_graphic('~'+18);                    
  result=1;
  keynone();
                
  for(i=0;i<1;)
  {
    j = keyscan(k);
    if(j==4)
    {
      display_squre(10,4,"OPEN  ");
      display_squre(68,4,"LOCK ");
      lcd_gotoxy(54,4); lcd_graphic('~'+15); lcd_graphic('~'+16); 
      lcd_gotoxy(54,5); lcd_graphic('~'+17); lcd_graphic('~'+18);            
      keynone();
      result=1;
    }
    if(j==6)
    {
      display_squre(10,4,"OPEN  ");
      display_squre(68,4,"LOCK ");
      lcd_gotoxy(113,4); lcd_graphic('~'+15); lcd_graphic('~'+16); 
      lcd_gotoxy(113,5); lcd_graphic('~'+17); lcd_graphic('~'+18);            
      keynone();
      result=2;
    }
    if(j==12) { i=2; keynone(); }
  }
  return result;
}

unsigned int fire_control(unsigned int result)
{
  unsigned int i=0;
  unsigned int j=0; 
  unsigned int k=0;
  
  display_squre(10,4,"          ");  
  display_squre(10,4,"OFF ");
  display_squre(70,4,"ON ");
  lcd_gotoxy(44,4); lcd_graphic('~'+15); lcd_graphic('~'+16); 
  lcd_gotoxy(44,5); lcd_graphic('~'+17); lcd_graphic('~'+18);                    
  result=1;
  keynone();
  
  voice_play(22);
  //SIREN_OFF
  
  door_close();  
  
  
                
  for(i=0;i<1;)
  {
    j = keyscan(k);
    if(j==4)
    {
      buzzer_key();
      display_squre(10,4,"OFF ");
      display_squre(70,4,"ON ");
      lcd_gotoxy(44,4); lcd_graphic('~'+15); lcd_graphic('~'+16); 
      lcd_gotoxy(44,5); lcd_graphic('~'+17); lcd_graphic('~'+18);            
      keynone();
      voice_play(22);
      //SIREN_OFF
      
      door_close();
         
    }
    if(j==6)
    {
      buzzer_key();
      display_squre(10,4,"OFF ");
      display_squre(70,4,"ON ");
      lcd_gotoxy(92,4); lcd_graphic('~'+15); lcd_graphic('~'+16); 
      lcd_gotoxy(92,5); lcd_graphic('~'+17); lcd_graphic('~'+18);            
      keynone();
      voice_play(20);            
      //SIREN_ON
      
      door_open();     
      
    }
    if(j==12) { i=2; result = 1; }
    if(j==10) { i=2; result = 2; }    
  }
  return result;
}

void version_display(unsigned int adc_result)
{
  lcd_gotoxy(99,5);
  if(version_set == 1)
  {
    lcd_byte('1');
    lcd_byte('.');                 
    lcd_byte('0');
    lcd_byte('0');
  }
  if(version_set == 2)
  {
    lcd_byte('1');
    lcd_byte('.');                 
    lcd_byte('0');
    lcd_byte('1');
  }  
  if(version_set == 3)
  {
    lcd_byte('2');
    lcd_byte('.');                 
    lcd_byte('0');
    lcd_byte('0');
  }  
  if(version_set == 4)
  {
    lcd_byte('2');
    lcd_byte('.');                 
    lcd_byte('0');
    lcd_byte('1');
  }  
  lcd_byte('V');  
}

void motor_frame()
{
  box_frame3();
  display_squre(10,0," DOOR SLT ");
}

void auto_frame()
{
  box_frame4();
  display_squre(8,0," AUTOTEST ");
}

void voice_frame()
{
  box_frame3();
  display_squre(8,0," VoiceSET ");
}
