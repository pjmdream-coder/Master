/******************************************************************************
    
    Copyright (C) 2010 SAEHAN Technology Limited.
    All rights reserved.    
    
    author    : PJM
    created   : 2010년7월10일
    filename  : deviceIO.h
    purpose   : Device Interface Layer 
    target mcu: 
    notes     : 
    history   : 
    
*******************************************************************************/

//GLOBAL TYPEDEF..
typedef unsigned char        U8;
typedef unsigned short       U16;
typedef unsigned long        U32;
typedef unsigned char        R8; //return-code
typedef signed	 char        S8;
typedef signed	 short       S16;
typedef signed	 long        S32;
typedef unsigned char        BLN; //boolean

#ifdef ATMEGA128

  #include <stdio.h>
  #include <stdlib.h>
  #include <inavr.h>
  #include <iom128.h>
  #include <ina90.h>

//Modeul define
  #define   module_buzzer   1
  #define   module_voice    1
  #define   module_rfid     1
  #define   module_serial   0
  #define   module_motor    1

//부팅시 테스트 디파인
  #define   boot_test_led        0    
  #define   boot_test_buzzer     0    
  #define   boot_test_voice      0    
  #define   boot_test_rfid       0    
  #define   boot_test_serial     0    
  #define   boot_test_motor      0    

//-------------------------------------------------------------------------------
//  MCU dependent Macros
//-------------------------------------------------------------------------------
//golbal 
  #define     NOOP()            __no_operation()

// RF
  #define     RF_ON             PORTD_Bit4=1;
  #define     RF_OFF            PORTD_Bit4=0;
 
//buzzer
  #define     BUZZ_ON           PORTD_Bit5=1;
  #define     BUZZ_OFF          PORTD_Bit5=0;

//ok_led
  #define     OK_LED_ON         PORTD_Bit6=1;
  #define     OK_LED_OFF        PORTD_Bit6=0;
 
//fail_led
  #define     FAIL_LED_ON       PORTD_Bit7=1;
  #define     FAIL_LED_OFF      PORTD_Bit7=0;      

// keypad light
  #define     key_light_ON      PORTE_Bit7=1;
  #define     key_light_OFF     PORTE_Bit7=0;

  #define     Enable_FND        //PORTF_Bit3=1;
  #define     Disable_FND       //PORTF_Bit3=0;

  #define     Enable_LCD        //PORTF_Bit1=1;
  #define     Disable_LCD       //PORTF_Bit1=0;

  #define     MOTOR_ON	         PORTE_Bit2=1;
  #define     MOTOR_OFF          PORTE_Bit2=0;
  
  #define     Switch1_OFF	 PORTG_Bit1=1;
  #define     Switch1_ON         PORTG_Bit1=0;
  
#define POWER_ON       PORTE_Bit4=0; 
#define POWER_OFF      PORTE_Bit4=1;   

  #define     check_switch()     (PINE&0x20)

  #define     check_sens_open()  (PINF&0x02)
  #define     check_sens_close() (PINF&0x04)	
  #define     check_sens_mag()   (PINF&0x08)	
  
  #define     Device_Power_enable  PORTB_Bit4=1;	
	
  #define	    POINT_WR_DATA(dat)   PORTC=dat

  #define     sbit res
  #define     clr res

  #define     sbit_a0                          PORTB_Bit6=1;         
  #define     clr_a0                           PORTB_Bit6=0;        

  #define     sbit_wr                          PORTB_Bit7=1;        
  #define     clr_wr                           PORTB_Bit7=0;        

  #define     sbit_rd
  #define     clr_rd

  #define     sbit_cs                          PORTB_Bit5=1;        
  #define     clr_cs                           PORTB_Bit5=0; 

  #define     Motor_run_open   PORTE_Bit2=1; PORTE_Bit3=0;
  #define     Motor_stop       PORTE_Bit2=0; PORTE_Bit3=0;                                                                              
  #define     Motor_run_close  PORTE_Bit2=0; PORTE_Bit3=1;                                           

  #define Chk_open()           (PINF&0x02)  // input(PINB&0x04)//(PORTB&0x04)
  #define Chk_close()          (PINF&0x04) // input(PINB&0x08)//(PORTB&0x08)

  #define Chk_position()       (PINF&0x08)
  #define Chk_RFSwitch()       (PIND&0x04)
#endif
//_________ io control _______________________

//#define		SET_WR_ADDR(reg)			(*(volatile U16*)(USB_ADDR))=reg
//#define		SET_WR_DATA(dat)			(*(volatile U16*)(USB_DATA))=dat
	
#define      UMO_RESET_IDLE_TICKS    100		//make sure that the reset pulse low enoug	
#define      UH_GET_g1MsecTicks	     0
		
#define	     DELAY_300USEC()				//DEV_WaitTicks(550)	//DEV_WaitTicks(100)=130msec
	
#define	     TIMEOUT_FACTOR			        //(200L) //TODO: get this value from "DEV_TEST_5_GetUsbTimoutFactor()"
#define	     START_TIMER(time)		   	//gUsbTimer=0; gUsbTimerEnd=(UH_USB_TIMEOUT_FACTOR*time);
#define	     CHECK_TIMEOUT()				//(gUsbTimer++>=gUsbTimerEnd)

#define      RES_OK      0x00
#define      RES_FAIL    0x80

#define	     TRUE        0x01
#define	     FALSE       0x00

#define PUT_STRING(a)    //TxString0(a) 
#define PUT_STRING_(a)     TxString0(a) 
#define UART_HEX2ASCII(a)  hex2asc(a) 

#define t_10ms          10000
#define t_500us         500
#define t_1ms           1000
#define t_2ms           2000
#define t_5ms           5000
#define t_50ms          50000
#define t_20ms          20000
#define t_8ms           8000

#define SET_NSS	        PORTB_Bit4=1; //P0_3
#define SET_SCK	        PORTB_Bit1=1;//P0_2
#define SET_MOSI	PORTB_Bit2=1;        // P0_0      // P1_0
#define SET_RST	        PORTG_Bit2=1;

#define CLR_NSS		PORTB_Bit4=0;//P0_3
#define CLR_SCK		PORTB_Bit1=0;//P0_2
#define CLR_MOSI	PORTB_Bit2=0;         // P0_0       // P1_0
#define CLR_RST         PORTG_Bit2=0;
#define CHK_MISO	(PINB&0x08)

#define RX_ADDR_INIT	-4
#define UART_IDLE	0x00
#define STX_ERROR	0xF1
#define ETX_ERROR	0xF2
#define CheckSum_ERROR	0xF3

//////////////////////////DEVICE UTIL FUNCTION/////////////////////////////
void MemFill(U8* buf, U8 val, U16 bytCnt);
void MemCopy(U8* pTrg, U8* pSrc, U16 bytCnt);
void Delay( U16 time );
R8   DEV_WaitMS(U16 msec);
void delay_long(U16 time);
void DEV_WaitTicks(U32 ticks);
void buzzer_on(U16 Time);
void buzzer_key();
void buzzer_ok(void);
void buzzer_fail();
void LED_all_on();
void LED_all_off();
void display_fnd(int total_point);
int random(void);
void Sleep10m(U8 delay);
void Fnd_ON(U8 num);
void key_light(void);                     // 숫자 입력시 FND ON
/////////////////////////TEST FUNCTION////////////////////////////////////
void Fnd_TEST(U8 count);
void led_test(U8 count);
void buz_test(U8 count);
void motor_test(void);
void mcu_port_init(void);
