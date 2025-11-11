/********************************************************************	
    author    : pjm, bsk, dongguk
    created   : 2011년 1월 25일
    filename  : main.c
    purpose   : PMC LOCK
    target mcu: atmega128
*********************************************************************/

#ifdef   ATMEGA128
#include "deviceIO.h"

#include "voice\Voice_FC10X.h"

#include "Motor\motor_ctrl.h"

#include "Display\Lcd.h"	
#include "Display\graphic_frame.h"

#include "Function\adc.h"
#include "Function\eeprom_id.h"
#include "Function\id_check.h"
#include "Function\key_lib.h"
#include "Function\timer_interupt.h"
#include "Function\detect_disconect.h"

#include  "RFID\common.h"

U8 iso14443a_buf_full_flag;
U8 iso15693_buf_full_flag;
U8 iso14443B_buf_full_flag;
extern unsigned char ACID[5];
extern unsigned char BCID[12];
extern unsigned char CCID[10];

extern void rfid_start(void);

extern unsigned int time_over;
extern unsigned int time_count;
unsigned int time_over_setting;

unsigned int version_set=0;
unsigned int lock_timer=0;
unsigned int adc_result_buf=0;

void main(void)
{    
  unsigned int version_buf[10] = {0x09,0x03,0x02,0x02,0x20,0x12,0xff,0xff,0xff,0xff};  
  unsigned int master_init[10] = {0x01,0x02,0x03,0x04,0xff,0xff,0xff,0xff,0xff,0xff};
  unsigned int eeprom_init[10] = {0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};       
  int i;
  
  mcu_port_init(); 
  oled_init();
  eeprom_ex_init();
  voice_main(); 
  
  idread_ex(2,version_buf);                  
  i = version_buf[5];                        // 보이스 설정값 불러오기
  voice_set(i);                              // 보이스 설정값 쓰기   
  
  timer_init();
  adc_init(); 
  ex_int_init();    
   
      
  
programstart:
  for(;;)
  {
    U8 j=0;    
    U8 k=0;
    U8 menu=2;   
    unsigned int id_chance=0;

    idread_ex(2,eeprom_init);
    if(eeprom_init[2] != 2)
    {
      idwrite_ex(0,master_init);    
      idwrite_ex(1,master_init);  
      idwrite_ex(2,version_buf);
    }
         
    LED_all_off();    
    clear_lcd();

//-----------------------------------------------//
//            MENU = 2 : PASSWORD                //
//-----------------------------------------------//
passward_start:                                  //
    if(menu==2)                                  //
    {                                            //
      unsigned int key_scan_buf[10] = {0xfe,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};     
      U8 result=0;                               // 입력된 키 값이 참인지 판별     
      U8 adc_remain_display;
      idread_ex(2,version_buf);                  //
      time_over_setting = version_buf[4]*250;    // 타이머 설정값 불러오기
      i = version_buf[5];                        // 보이스 설정값 불러오기
      voice_set(i);                              // 보이스 설정값 쓰기
                                                 //
      clear_lcd();                               // 화면 초기
      LED_all_off();                             // LED 다 끄기
      password_frame();                          // 
      voice_play(9);                             // 음성으로 알려주기 
      keynone();                                 // 키 아무것도 안 눌림 대기
      timer0_start();                            // timer0 스타트 
      j=0;                                       //  
                                                 // 
      adc_result_buf = adc_start(adc_result_buf);// ADC 체크
      adc_result_buf = adc_start(adc_result_buf);// ADC 체크
      delay_long(3);
      adc_remain_display = adc_warning_display(adc_result_buf);       // 일정값 이하면 위험 알림
      detect_disconect1();      
                                                 //      
      for(i=0;i<10;)                             // <키 10개 입력>
      {                        	                 //                               
        if(adc_remain_display==1)
        {
          adc_result_buf = adc_start(adc_result_buf);
          adc_warning_display2(adc_result_buf);
        }           //
        j=j+1;                                   //
        if((j%2)==1)                             //
        {                                        //   
          TRH031M_INIT();                        //
          ISO14443A();                           //    <RFID A 작동>--┐
          if(iso14443a_buf_full_flag)            //     | 플래그 판단 |      
          {                                      //     |             |
            Buz_open();                          //     |             |
            for(i=0;i<5;i++) key_scan_buf[i]=ACID[i];// | A값 처리    |
            iso14443a_buf_full_flag=0; i=10; break;//   |플래그 다운  |
          }                                      //     └------------┘
        }                                        //
                                                 //
        if((j%2)==0)                             //
        {                                        //
          TRH031M_INIT();                        //
          ISO15693();		                 //    <RFID C 작동>--┐
          if(iso15693_buf_full_flag)             //     | 플래그 판단 |     
          {                                      //     |             |
            Buz_open();                          //     |             |
            for(i=0;i<10;i++) key_scan_buf[i]=CCID[i];//| C값 처리    |
            iso15693_buf_full_flag=0; i=10; break; //   | 플래그 다운 |
          }                                      //     └------------┘                              
        }                                        //          
        key_scan_buf[i] = keyscan(k);            //  키 스캔 하기
        i = keyprocess(key_scan_buf[i],i,1);     //  키 스캔 값 처리
        if(i==14) { timer_cut(); menu=3; goto master_start;}  //  * + # 메뉴 모드로 가자    
        //if(i==15) { POWER_OFF   }                                                     //        
                                                 //
        if(time_over==1)                         // <입력 시간 초과>-------┐
        {                                        //  |                     |
          timer_cut();                           //  |                     |
          buzzer_fail();                         //  |                     |
          display_squre2(4,4," TIME OVER  ");    //  | 화면으로 알려주기   |       
          voice_play(10);                        //  | 부저로 알려주기     |
          delay_long(30000);                     //  | 조금 기달리자       |
          clear_lcd();                           //  | 꺼지기전 LCD 클리어 |
          POWER_OFF                              //  | 처음 으로           |
        }                                        //  └--------------------┘
      }                                          //
                                                 //
      if(i>19)                                   // <지워진 킨 채우기기>---┐
      {                                          //  |                     |
        timer_cut();                             //  |                     |
        j=0; j=i-20;                             //  |                     |
        if(j==0) { }                             //  |                     |
        else {                                   //  |                     |
          for(;j<10;j++)                         //  |                     |
          {key_scan_buf[j] = 0xff; } } i=10;     //  └--------------------┘  
      }                                          //
                                                 // 
      if(i==10)                                  // <아이디 체크 알고리즘>-┐
      {                                          //  |                     |
        result = id_check(key_scan_buf,2);       //  | 마스터 키 인지 확인 |
        if(result==1)                            //  | 맞음                |
        {                                        //  |                     |
          menu = id_result(result,3);            //  | 마스터 오픈 설정    |
          menu = 0;                              //  | 처음으로            |
        }                                        //  |                     | 
        if(result==0)                            //  | 마스터 키가 아님    |
        {                                        //  |                     |
          result = id_check(key_scan_buf,1);     //  | 키 값 확인하기      |
          menu = id_result(result,1);            //  | 확인후 문열기       |
        }                                        //  |                     |
        delay_long(20000);                       //  | 잠시 대기           |
      }                                          //  └--------------------┘  
                                                 //    
      if(result==0)                              // <아이디 틀림 3번 봐주기>-┐
      {                                          // |                        |
        if(id_chance>1) { POWER_OFF  }           // |                        |
        id_chance=id_chance+1;                   // |                        |
        goto passward_start;                     // |                        |
      }                                          // └-----------------------┘  
    }                                            //
//-----------------------------------------------//        

    id_chance=0;        

//-----------------------------------------------//
//            MENU = 3 : MASTER                  //
//-----------------------------------------------//
master_start:                                    //
    if(menu==3)                                  //
    {                                            //
      unsigned int key_scan_buf[10] = {0xfe,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};     
      unsigned int result = 0;                   //
      clear_lcd();                               // 화면 초기
      masterpassword_frame();                    // % graphic_frame.h
      timer0_start();                            // timer0 스타트       
      keynone();                                 // 키 채터링 방지           
      for(i=0;i<10;)                             // <키 10개 입력>
      {                        	                 // 
        key_scan_buf[i] = keyscan(k);            //  : 키 스캔 하기
        i = keyprocess(key_scan_buf[i],i,1);     //  : 키 스캔 값 처리
        if(i==15){menu=2; goto passward_start;}  // 뒤로 가기 
        if(time_over==1)                         // <입력 시간 초과>-------┐
        {                                        //  |                     |
          timer_cut();                           //  |                     |
          display_squre2(4,4," TIME OVER  ");    //  | 화면으로 알려주기   |       
          voice_play(10);                        //  | 음성으로 알려주기   |
          buzzer_fail();                         //  | 부저로 알려주기     |
          delay_long(30000);                     //  | 조금 기달리자       |
          clear_lcd();                           //  | 꺼지기전 LCD 클리어 |
          POWER_OFF                              //  | 처음 으로           |          
        }                                        //  └--------------------┘             
      }                                          //      
      if(i>19)                                   // <지워진 킨 채우기기>---┐
      {                                          //  |                     |
        timer_cut();                             //  |                     |
        j=0; j=i-20;                             //  |                     |
        if(j==0) { }                             //  |                     |
        else {                                   //  |                     |
          for(;j<10;j++)                         //  |                     |
          {key_scan_buf[j] = 0xff; } } i=10;     //  └--------------------┘  
      }                                          // 
      if(i==10)                                  // <마스터 체크 알고리즘>-┐
      {                                          //  |                     |
        result = id_check(key_scan_buf,2);       //  | result = 1 : ID 침  |
        menu = id_result(result,2);              //  | 확인후 매뉴모드     |
        delay_long(10000);                       //  | 잠시 대기           |
      }                                          //  └--------------------┘        
                                                 //
      if(result==0)                              // <아이디 틀림 3번 봐주기>-┐
      {                                          // |                        |
        if(id_chance>1) { POWER_OFF  }           // |                        |
        id_chance=id_chance+1;                   // |                        |
        goto passward_start;                     // |                        |
      }                                          // └-----------------------┘  
    }                                            //    
//-----------------------------------------------//


//-----------------------------------------------//
//            MENU = 4 : MENU MODE               //
//-----------------------------------------------//
menustart:                                       //
    if(menu==4)                                  //
    {                                            //
      U8 menu_sel=0;                             // 메뉴 번호
      U8 page=1;                                 // 메뉴 번호
      idread_ex(2,version_buf);                  //
      time_over_setting = version_buf[4]*250;    //       
      LED_all_off();                             //
      clear_lcd();                               // 화면 초기화
      menu_frame();                              // % graphic_frame.h
      keynone();                                 // 키 채터링 방지                                                              
      timer0_start();                            // timer0, 입력시간 초과 판단 시작                  
      for(;;)                                    //
      {                                          //
        j = keyscan(k);                          // 키값 입력
        menu_sel=key_menu(j,menu_sel);           // 키값 처리
        if(page==menu_sel) { }                   // 화면 그대로
        else { window_frame(menu_sel); }         // 화면 갱신 
        if(menu_sel>29) {menu_sel -= 29; break;} // 해당 메뉴로 고고~
        if(menu_sel==20){ goto programstart; }   // 프로그램 처음으로
        page=menu_sel;                           // 화면 갱신 버프        
        if(time_over==1)                         // <입력 시간 초과>-------┐
        {                                        //  |                     |
          display_squre2(4,2,"            ");    //  | 화면으로 알려주기   |
          display_squre2(4,4,"            ");    //  | 화면으로 알려주기   |       
          display_squre2(4,3," TIME OVER  ");    //  | 화면으로 알려주기   |       
          voice_play(10);                        //  | 음성으로 알려주기   |
          FAIL_LED_ON                            //  | LED로 알려주기      |
          buzzer_fail();                         //  | 부저로 알려주기     |
          delay_long(15000);                     //  | 조금 기달리자       |
          clear_lcd();                           //  | 꺼지기전 LCD 클리어 |
          POWER_OFF                              //  | 전원 차단           |
          delay_long(15000);                     //  | 조금 기달리자       |
        }                                        //  └--------------------┘                
      }                                          //            
      clear_lcd();                               // 화면 초기화
                                                 //            
//--------menu_select 1 : MASTER EDIT -----------//
re_master_edit:                                  //
      if(menu_sel==1 | menu_sel==0 )             // 
      {                                          //
        unsigned int result=0;                   // 
        unsigned int key_scan_buf[10] = {0xfe,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};             
        edit_master_frame();                     //  % graphic_frame.h       
        keynone();                               // 키 채터링 방지                                                
        voice_play(9);                           // 번호를 입력하세요
        timer0_start();                          // timer0, 입력시간 초과 판단 시작 
        for(i=0;i<10;)                           //
        {                                	 //
          key_scan_buf[i] = keyscan(k);          // 아이디 입력
          i = keyprocess(key_scan_buf[i],i,2);   // 입력 처리 
                                                 //
          if(i==15) { timer_cut(); goto menustart;} // 등록 취소, 메뉴 처음으로
          if(time_over==1)                       // <입력 시간 초과>-------┐
          {                                      //  |                     |
            timer_cut();                         //  |                     |
            display_squre2(4,3," TIME OVER  ");  //  | 화면으로 알려주기   |       
            voice_play(10);                      //  | 음성으로 알려주기   |
            buzzer_fail();                       //  | 부저로 알려주기     |
            delay_long(30000);                   //  | 조금 기달리자       |
            clear_lcd();                         //  | 꺼지기전 LCD 클리어 |
            goto menustart;                      //  | 처음 으로           |
          }                                      //  └--------------------┘
        }                                        //
        if(i>19) { unsigned int j=i-20; for(;j<10;j++) {key_scan_buf[j] = 0xff; }} // 아이디 한칸 지우거 없애기
        result = edit_master(key_scan_buf);      // 아이디 등록 처리
        if(result==2) { timer_cut(); goto re_master_edit; }   // 아이디 다시 등록
        if(result==0) { timer_cut(); goto menustart; }   // 아이디 다시 등록
      }                                          //
                                                 //
//--------menu_select 2 : ID EDIT ---------------//
restart_id_edit:                                 //
      if(menu_sel==2)                            //
      {                                          //
        unsigned int all_del_mode=0;             // 모든 아이디 지우기 변수
        unsigned int result=0;                   //
        unsigned int key_scan_buf[10] = {0xfe,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};             
        edit_id_frame();                         //  % graphic_frame.h
        keynone();                               // 키 채터링 방지                                                
        voice_play(9);                           // 번호를 입력하세요
        timer0_start();                          // timer0, 입력시간 초과 판단 시작                                  
        for(i=0;i<10;)                           //
        {                                	 // 
          key_scan_buf[i] = keyscan(k);          // 아이디 입력
          i = keyprocess(key_scan_buf[i],i,2);   // 아이디 처리
                                                 //
          if(key_scan_buf[0]==0 & key_scan_buf[1]==0 & key_scan_buf[2]==0)   // 올 델올 모드임
          { all_del_mode=1; goto id_edit_result;}// 올 델임          
                                                 //
          if(i==15) { timer_cut(); goto menustart;}           // 메뉴 처음으로
                                                 //
          if(time_over==1)                       // <입력 시간 초과>-------┐
          {                                      //  |                     |
            timer_cut();                         //
            display_squre2(4,3," TIME OVER  ");  //  | 화면으로 알려주기   |       
            voice_play(10);                      //  | 음성으로 알려주기   |
            buzzer_fail();                       //  | 부저로 알려주기     |
            delay_long(30000);                   //  | 조금 기달리자       |
            clear_lcd();                         //  | 꺼지기전 LCD 클리어 |
            goto menustart;                      //  | 처음 으로           |
          }                                      //  └--------------------┘  
        }                                        //  
        if(i>20)                                 // <지워진 키 채우기>-----┐
        {                                        //  |                     |
          j=i-20;                                //  | key_scan_buf =      |
          for(;j<10;j++){key_scan_buf[j]=0xff;}  //  | xx xx xx ff ff .... |
        }                                        //  └--------------------┘
        keynone();                               // 키 채터링 방지                                                                                                 
        result = edit_id_frame2(result);         // 입력값 처리 
        if(result==0) { goto restart_id_edit; }  //    
        else                                     //
        {                                        //
id_edit_result:                                  //
          edit_id(key_scan_buf,result,all_del_mode); // 입력값 처리 결과
          goto restart_id_edit;                  // 아이디 수정 처음으로
        }                                        //
      }                                          //
                                                 //
//--------menu_select 3 : RFID EDIT -------------//
      if(menu_sel==3)                            //
      {                                          // 
        unsigned int key_scan_buf[10] = {0xfe,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};             
        unsigned int result=0;                   //
        edit_tag_frame();                        //
        keynone();                               // 키 채터링 방지                                                
        voice_play(9);                           // 번호를 입력하세요
        timer0_start();                          // timer0, 입력시간 초과 판단 시작 
        TRH031M_INIT();                          // RFID 초기화 
        for(result=0;result<1;)                  //
        {                                        //
          ISO14443A();                           // <RFID A 시작>----┐
          if(iso14443a_buf_full_flag)            //  | A값 입력 받음 |
          {                                      //  | A값 처리      |
            for(i=0;i<5;i++)                     //  |               |
            {                                    //  |               |
              key_scan_buf[i]=ACID[i];           //  | A값 옮기기    |
            }                                    //  |               |
            buzzer_ok();                         //  | 부저 알리기   |            
            iso14443a_buf_full_flag=0;           //  | 플래그 다운   |
            result=1;                            //  | A값 처리 완료 |
          }                                      //  └--------------┘
                                                 //
          ISO14443B();				 // <RFID B 시작>----┐
          if(iso14443B_buf_full_flag)            //  | B값 입력 받음 |
          {                                      //  | B값 처리      |
            for(i=0;i<5;i++)                     //  |               |
            {                                    //  |               |
              key_scan_buf[i]=BCID[i];           //  | B값 옮기기    |
            }                                    //  |               |
            buzzer_ok();                         //  | 부저 알리기   |                        
            iso14443B_buf_full_flag=0;           //  | 플래그 다운   |
            result=1;                            //  | B값 처리 완료 |
          }                                      //  └--------------┘
                                                 //
          ISO15693();		                 // <RFID C 시작>----┐
          if(iso15693_buf_full_flag)             //  | C값 입력 받음 |
          {                                      //  | C값 처리      |
            for(i=0;i<10;i++)                    //  |               |
            {                                    //  |               |
              key_scan_buf[i]=CCID[i];           //  | C값 옮기기    |              
            }                                    //  |               |
            buzzer_ok();                         //  | 부저 알리기   |                        
            iso15693_buf_full_flag=0;            //  | 플래그 다운   |
            result=1;                            //  | C값 처리 완료 |
          }                                      //  └--------------┘ 
                                                 //
          TRH031M_INIT();                        // RFID 초기화
                                                 //
          j = keyscan(k);	                 // <키 값 입력>---------┐                                                 
          if(j==10){timer_cut(); goto menustart;}// | 메뉴 처음으로      |
                                                 // └-------------------┘
                                                 //
          if(time_over==1)                       // <입력 시간 초과>-------┐
          {                                      //  |                     |
            timer_cut();                         //
            display_squre2(4,3," TIME OVER  ");  //  | 화면으로 알려주기   |       
            voice_play(10);                      //  | 음성으로 알려주기   |
            buzzer_fail();                       //  | 부저로 알려주기     |
            delay_long(30000);                   //  | 조금 기달리자       |
            clear_lcd();                         //  | 꺼지기전 LCD 클리어 |
            goto menustart;                      //  | 처음 으로           |
          }                                      //  └--------------------┘
        }                                        //
        result = edit_tag_frame2(result);        // 입력값 판단하기
        edit_rfid(key_scan_buf,result);          // 입력값 처리 결과
        goto restart_id_edit;                    // 아이디 수정 처음으로
      }                                          //
                                                 //
//--------menu_select 4 : ID SEARCH -------------//
      if(menu_sel==4)                            //
      {                                          //
        U8 address_page=0;                       // EEPROM 읽을 주소 값
        page=0;                                  // EEPROM 읽을 주소 값
        i=1;                                     //        
        idsearch_frame1();                       // % graphic_frame.h
        timer0_start();                          // timer0, 입력시간 초과 판단 시작                                  
        keynone();                               // 키 채터링 방지                                                        
        for(;;)                                  //
        {                                        //
          j = keyscan(k);	                 // 키 값 입력
          if(j==2)  { time_count=0; if(page>0) { page = page -3; } keynone(); }   // 이전 페이지로
          if(j==8)  { time_count=0; if(9>page) { page = page +3; } keynone(); }   // 다음 페이지로
          if(j==4)  { time_count=0; if(address_page>0)    { address_page = address_page-1; } keynone(); }  //이전 주소로
          if(j==6)  { time_count=0; if(20>address_page)   { address_page = address_page+1; } keynone(); }  // 다음 주소로
          if(j==12) { goto programstart;}        // 프로그램 처음으로
          if(j==10) { goto menustart;}           // 메뉴 처음으로
          if(i==page) { }                        // 화면 그대로
          else { idsearch_frame2(page,address_page); }   // 화면 새로고침
          if(k==address_page) { }                // 화면 그대로 
          else { idsearch_frame2(page,address_page); }   // 화면 새로고침
          i=page;                                // 화면 처리 버프
          k=address_page;                        // 화면 처리 버프
                                                 //
          if(time_over==1)                       // <입력 시간 초과>-------┐
          {                                      //  |                     |
            display_squre2(4,3," TIME OVER  ");  //  | 화면으로 알려주기   |       
            voice_play(10);                      //  | 음성으로 알려주기   |
            FAIL_LED_ON                          //  | LED로 알려주기      |
            buzzer_fail();                       //  | 부저로 알려주기     |
            delay_long(15000);                   //  | 조금 기달리자       |
            clear_lcd();                         //  | 꺼지기전 LCD 클리어 |
            goto menustart;                      //  |                     |
          }                                      //  └--------------------┘                
        }                                        //        
      }                                          //
                                                 //
//--------menu_select 5 : version ---------------//
      if(menu_sel==5)                            //
      {                                          //                                                                      //      
        idread_ex(2,version_buf);                //
        version_set = version_buf[1];            //
        version_frame1();                        //  % graphic_frame.h      
        keynone();                               // 키 채터링 방지                                                        
        timer0_start();                          // timer0, 입력시간 초과 판단 시작                                              
        for(j=0;;)                               //
        {                                        //
          j = keyscan(k);	                 // 키 값 입력
          if(j==2)  { buzzer_key(); if(version_set<4) { version_set = version_set+1; } time_count=0; keynone(); } // 이전 페이지로
          if(j==8)  { buzzer_key(); if(version_set>1) { version_set = version_set-1; } time_count=0; keynone(); } // 다음 페이지로
          if(j==10) { buzzer_fail(); display_squre(7,4,"Cancel    ");                                                          delay_long(2000); goto menustart; }        // 프로그램 처음으로
          if(j==12) { buzzer_ok();   display_squre(7,4,"OK SAVE   "); version_buf[1] = version_set; idwrite_ex(2,version_buf); delay_long(2000); goto menustart; }           // 메뉴 처음으로
                                                 //
          if(version_set == 1) { display_squre(7,4,"v 1.00"); }
          if(version_set == 2) { display_squre(7,4,"v 1.01"); }                   
          if(version_set == 3) { display_squre(7,4,"v 2.00"); }          
          if(version_set == 4) { display_squre(7,4,"v 2.01"); }          
                                                 //          
          if(time_over==1)                       // <입력 시간 초과>-------┐
          {                                      //  |                     |
            timer_cut();                         //  |                     |  
            display_squre2(4,3," TIME OVER  ");  //  | 화면으로 알려주기   |       
            voice_play(10);                      //  | 음성으로 알려주기   |
            buzzer_fail();                       //  | 부저로 알려주기     |
            delay_long(30000);                   //  | 조금 기달리자       |
            clear_lcd();                         //  | 꺼지기전 LCD 클리어 |
            goto menustart;                      //  | 처음 으로           |
          }                                      //  └--------------------┘
        }                                        //        
      }                                          //
//--------menu_select 6 : battery ---------------//
      if(menu_sel==6)                            //
      {                                          //
        battery_frame1();                        //  % graphic_frame.h
        keynone();                               // 키 채터링 방지     
        timer_cut();                             //                   
        timer0_start();                          // timer0, 입력시간 초과 판단 시작                                                     
        for(j=0;;)                               //
        {                                        //
          adc_result_buf = adc_start(adc_result_buf);
          battery_frame2(adc_result_buf);        // % graphic_frame.h
                                                 //
          j = keyscan(k);	                 // 키 값 입력      
          if(j==10) { buzzer_key(); timer_cut(); delay_long(2000); goto menustart;}           // 메뉴 처음으로
                                                 //
          if(time_over==1)                       // <입력 시간 초과>-------┐
          {                                      //  |                     |
            timer_cut();                         //  |                     |
            display_squre2(4,3," TIME OVER  ");  //  | 화면으로 알려주기   |       
            voice_play(10);                      //  | 음성으로 알려주기   |
            buzzer_fail();                       //  | 부저로 알려주기     |
            delay_long(30000);                   //  | 조금 기달리자       |
            clear_lcd();                         //  | 꺼지기전 LCD 클리어 |
            goto menustart;                      //  | 처음 으로           |
          }                                      //  └--------------------┘
        }                                        //
      }                                          //
                                                 //
//--------menu_select 7 : credit ----------------//
      if(menu_sel==7)                            //
      {                                          //
        credits_frame();                         //  % graphic_frame.h                
        keynone();                               // 키 채터링 방지                                                        
        timer0_start();                          // timer0, 입력시간 초과 판단 시작                                                  
        for(j=0;;)                               //
        {                                        //
          j = keyscan(k);                        // 키 값 대기
          menu_sel=key_menu(j,menu_sel);         // 키 값 처리 
          if(menu_sel>30) { goto programstart; } // 메뉴 처음으로 
          if(menu_sel==20) { goto menustart; }   // 프로그램 처음으로
                                                 //
          if(time_over==1)                       // <입력 시간 초과>-------┐
          {                                      //  |                     |
            display_squre2(4,3," TIME OVER  ");  //  | 화면으로 알려주기   |       
            voice_play(10);                      //  | 음성으로 알려주기   |
            FAIL_LED_ON                          //  | LED로 알려주기      |
            buzzer_fail();                       //  | 부저로 알려주기     |
            delay_long(15000);                   //  | 조금 기달리자       |
            clear_lcd();                         //  | 꺼지기전 LCD 클리어 |
            goto menustart;                      //  | 메뉴 처음으로       |
          }                                      //  └--------------------┘                
        }                                        //
      }                                          //
                                                 //
//--------menu_select 8 : timer set -------------//
      if(menu_sel==8)                            //      
      {                                          //
        unsigned int timer_set_buf=10;           //
        idread_ex(2,version_buf);                // 
        timer_set_buf = version_buf[4];          //
        timer_set_frame();                       //
        keynone();                               // 키 채터링 방지                                                        
        timer0_start();                          // timer0, 입력시간 초과 판단 시작                                                                        
        lock_timer = timer_set_buf;              //        
        for(j=0;;)                               //
        {                                        //                                                 /    
          j = keyscan(k);	                 // 키 값 입력         
          if(j==2) { buzzer_key(); time_count=0; timer_set_buf=timer_set_buf+1; keynone(); }
          if(j==8) { buzzer_key(); time_count=0; timer_set_buf=timer_set_buf-1; keynone(); }                                                 //     
                                                 //
          if(j==10)                              // <설정값 저장안함>---┐
          {                                      // |                   |
            buzzer_fail();                       // |                   |
            display_squre(7,4,"Cancel    ");     // |                   |
            delay_long(2000);                    // |                   |
            goto menustart;                      // | 메뉴 처음으로     |
          }                                      // └------------------┘
                                                 //
          if(j==12)                              // <설정값 저장>-------┐
          {                                      // |                   |
            buzzer_ok();                         // |                   |
            version_buf[4] = timer_set_buf;      // | 설정값 저장하기   |
            idwrite_ex(2,version_buf);           // |                   |
            display_squre(7,4,"TIME SAVE ");     // |                   |
            delay_long(2000);                    // |                   |
            goto menustart;                      // | 메뉴 처음으로     |
          }                                      // └------------------┘
                                                 // 
          display_squre(7,4,"TIME = ");          // <설정값 표시>-------┐
          lcd_squre(84,4,'0'+timer_set_buf/10);  // |                   |
          lcd_squre(96,4,'0'+timer_set_buf%10);  // └------------------┘   
                                                 //          
          if(time_over==1)                       // <입력 시간 초과>-------┐
          {                                      //  |                     |
            timer_cut();                         //  |                     |
            display_squre2(4,3," TIME OVER  ");  //  | 화면으로 알려주기   |       
            voice_play(10);                      //  | 음성으로 알려주기   |
            buzzer_fail();                       //  | 부저로 알려주기     |
            delay_long(30000);                   //  | 조금 기달리자       |
            clear_lcd();                         //  | 꺼지기전 LCD 클리어 |
            goto menustart;                      //  | 처음 으로           |
          }                                      //  └--------------------┘
        }                                        //
      }                                          //      
//-----------------------------------------------//  

//--------menu_select 9 : voice set -------------//
      if(menu_sel==9)                            //      
      {                                          //
        unsigned int voice_mag=0x12;             //
        idread_ex(2,version_buf);                // 
        voice_mag = version_buf[5];              //
        voice_frame();                           //
        keynone();                               // 키 채터링 방지                                                        
        timer0_start();                          // timer0, 입력시간 초과 판단 시작                                                                               
        for(j=0;;)                               //
        {                                        //                                                
          j = keyscan(k);	                 // 키 값 입력         
          if(j==8) { buzzer_key(); time_count=0; if(voice_mag<0x4E) { voice_mag = voice_mag + 10;} else { voice_mag = 0x12; } voice_set(voice_mag); voice_play(25); keynone(); }
          if(j==2) { buzzer_key(); time_count=0; if(voice_mag>0x12) { voice_mag = voice_mag - 10;} else { voice_mag = 0x4E; } voice_set(voice_mag); voice_play(25); keynone(); }                                                 //     
                                                 //
          if(j==10)                              // <설정값 저장안함>---┐
          {                                      // |                   |
            buzzer_fail();                       // |                   |
            display_squre(7,4,"Cancel    ");     // |                   |
            delay_long(2000);                    // |                   |
            goto menustart;                      // | 메뉴 처음으로     |
          }                                      // └------------------┘
                                                 //
          if(j==12)                              // <설정값 저장>-------┐
          {                                      // |                   |
            buzzer_ok();                         // |                   |
            version_buf[5] = voice_mag;          // |                   |
            idwrite_ex(2,version_buf);           // | 설정값 저장하기   |
            display_squre(7,4,"SET SAVE  ");     // |                   |
            delay_long(2000);                    // |                   |
            goto menustart;                      // | 메뉴 처음으로     |
          }                                      // └------------------┘
                                                 //
                                                 // <설정값 표시>-------┐ 
          display_squre(10,4,"VOL : ");       // |                   |
          lcd_squre(74,4,'0'+((80-voice_mag)/10));// |                   |
                                                  //          
          if(time_over==1)                       // <입력 시간 초과>-------┐
          {                                      //  |                     |
            timer_cut();                         //  |                     |
            display_squre2(4,3," TIME OVER  ");  //  | 화면으로 알려주기   |       
            voice_play(10);                      //  | 음성으로 알려주기   |
            buzzer_fail();                       //  | 부저로 알려주기     |
            delay_long(30000);                   //  | 조금 기달리자       |
            clear_lcd();                         //  | 꺼지기전 LCD 클리어 |
            goto menustart;                      //  | 처음 으로           |
          }                                      //  └--------------------┘
        }                                        //
      }                                          //      
//-----------------------------------------------//     
   
    }
  }
}
#endif
