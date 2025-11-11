//--------------------------------------------------OLDE.c------------------------------------//
/**********************************************************************************************

   Project Code   : 00060
   Dot Matrix     : 128*64
   Driver IC      : SSD1305z
   Interface      : 8-bit 68XX/80XX Parallel, 4-wire SPI ,8080Apply
   Revision       : A/00
   Date           : 2010/8/20
   Editor         : 
   Note           :
   Copyright (c) park jae min

**********************************************************************************************/
//   VCC[V]= 12
//  R1[ohm]= 910k
//************************************************************************************************/

#include "..\deviceIO.h"

unsigned char  asc[]=
{		                         
  0x3E,0x51,0x49,0x45,0x3E,	//   ( 16)  0 - 0x0030 Digit Zero
  0x00,0x42,0x7F,0x40,0x00,	//   ( 17)  1 - 0x0031 Digit One
  0x42,0x61,0x51,0x49,0x46,	//   ( 18)  2 - 0x0032 Digit Two
  0x21,0x41,0x45,0x4B,0x31,	//   ( 19)  3 - 0x0033 Digit Three
  0x18,0x14,0x12,0x7F,0x10,	//   ( 20)  4 - 0x0034 Digit Four
  0x27,0x45,0x45,0x45,0x39,	//   ( 21)  5 - 0x0035 Digit Five
  0x3C,0x4A,0x49,0x49,0x30,	//   ( 22)  6 - 0x0036 Digit Six
  0x01,0x71,0x09,0x05,0x03,	//   ( 23)  7 - 0x0037 Digit Seven
  0x36,0x49,0x49,0x49,0x36,	//   ( 24)  8 - 0x0038 Digit Eight
  0x06,0x49,0x49,0x29,0x1E,	//   ( 25)  9 - 0x0039 Dight Nine
  0x7E,0x11,0x11,0x11,0x7E,	//   ( 33)  A - 0x0041 Latin Capital Letter A
  0x7F,0x49,0x49,0x49,0x36,	//   ( 34)  B - 0x0042 Latin Capital Letter B
  0x3E,0x41,0x41,0x41,0x22,	//   ( 35)  C - 0x0043 Latin Capital Letter C
  0x7F,0x41,0x41,0x22,0x1C,	//   ( 36)  D - 0x0044 Latin Capital Letter D
  0x7F,0x49,0x49,0x49,0x41,	//   ( 37)  E - 0x0045 Latin Capital Letter E
  0x7F,0x09,0x09,0x09,0x01,	//   ( 38)  F - 0x0046 Latin Capital Letter F
  0x3E,0x41,0x49,0x49,0x7A,	//   ( 39)  G - 0x0047 Latin Capital Letter G
  0x7F,0x08,0x08,0x08,0x7F,	//   ( 40)  H - 0x0048 Latin Capital Letter H
	
  0x00,0x41,0x7F,0x41,0x00,	//   ( 41)  I - 0x0049 Latin Capital Letter I
  0x20,0x40,0x41,0x3F,0x01,	//   ( 42)  J - 0x004A Latin Capital Letter J
  0x7F,0x08,0x14,0x22,0x41,	//   ( 43)  K - 0x004B Latin Capital Letter K
  0x7F,0x40,0x40,0x40,0x40,	//   ( 44)  L - 0x004C Latin Capital Letter L
  0x7F,0x02,0x0C,0x02,0x7F,	//   ( 45)  M - 0x004D Latin Capital Letter M
  0x7F,0x04,0x08,0x10,0x7F,	//   ( 46)  N - 0x004E Latin Capital Letter N
  0x3E,0x41,0x41,0x41,0x3E,	//   ( 47)  O - 0x004F Latin Capital Letter O
  0x7F,0x09,0x09,0x09,0x06,	//   ( 48)  P - 0x0050 Latin Capital Letter P
  0x3E,0x41,0x51,0x21,0x5E,	//   ( 49)  Q - 0x0051 Latin Capital Letter Q
  0x7F,0x09,0x19,0x29,0x46,	//   ( 50)  R - 0x0052 Latin Capital Letter R
  0x46,0x49,0x49,0x49,0x31,	//   ( 51)  S - 0x0053 Latin Capital Letter S
  0x01,0x01,0x7F,0x01,0x01,	//   ( 52)  T - 0x0054 Latin Capital Letter T
  0x3F,0x40,0x40,0x40,0x3F,	//   ( 53)  U - 0x0055 Latin Capital Letter U	0x1F,0x20,0x40,0x20,0x1F,	//   ( 54)  V - 0x0056 Latin Capital Letter V
  0x3F,0x40,0x38,0x40,0x3F,	//   ( 55)  W - 0x0057 Latin Capital Letter W
  0x63,0x14,0x08,0x14,0x63,	//   ( 56)  X - 0x0058 Latin Capital Letter X
  0x07,0x08,0x70,0x08,0x07,	//   ( 57)  Y - 0x0059 Latin Capital Letter Y
  0x61,0x51,0x49,0x45,0x43,	//   ( 58)  Z - 0x005A Latin Capital Letter Z
  0x00,0x7F,0x41,0x41,0x00,	//   ( 59)  [ - 0x005B Left Square Bracket
  0x00,0x41,0x41,0x7F,0x00,	//   ( 61)  ] - 0x005D Right Square Bracket
  0x14,0x08,0x3E,0x08,0x14,	//   ( 10)  * - 0x002A Asterisk		
};

void writecommand(unsigned char command);
void writedate(unsigned char date);
void display(unsigned int state);
void full_clr (unsigned int state);
void grid (unsigned int state);

void writecommand(unsigned char command) 	
{
  clr_a0  //a0=0;
  clr_cs  //cs=0;
  clr_wr  //wr=0;
  PORTC=command;
  sbit_wr //wr=1;
  sbit_cs //add jm
  sbit_a0 //add jm
}
void writedate(unsigned char date)		
{
  sbit_a0
  clr_cs
  clr_wr
  PORTC=date;
  sbit_wr
  sbit_cs
  sbit_a0 
}

void display(unsigned int state)						
{
  unsigned char k,i;
  writecommand(0xaf);
  writecommand(0x40);
  for(k=0;k<8;k++)
  {		
    writecommand(0xb0+k);
    writecommand(0x10);
    writecommand(0x00);
    for(i=0;i<128;i++)
    {
      writedate(state);
      state=~state;
    }
  }					
}

void full_clr (unsigned int state)						
{
  unsigned char k,i;	
  writecommand(0xaf);
  writecommand(0x40);
  for(k=0;k<8;k++)
  {		
    writecommand(0xb0+k);
    writecommand(0x10);
    writecommand(0x00);
    for(i=0;i<128;i++)
    {
    writedate(state);
    }
  }				
}


void grid (unsigned int state)
{
  unsigned char k,i;
  for(k=0;k<8;k++)
  {
    writecommand(0xb0+k);
    writecommand(0x10);
    writecommand(0x04);
    for(i=0;i<8;i++)
    {	
      writedate(state);
      writedate(state);
      writedate(state);
      writedate(state);
      writedate(state);
      writedate(state);
      writedate(state);
      writedate(state);
      state=~state;
      writedate(state);
      writedate(state);
      writedate(state);
      writedate(state);
      writedate(state);
      writedate(state);
      writedate(state);
      writedate(state);
    }
  }
}

void oled_init(void)
{
  writecommand(0xae);	
  writecommand(0xa1);
  writecommand(0xda);
  writecommand(0x12);
  writecommand(0xc8);
  writecommand(0xa8);
  writecommand(0x3f);
  writecommand(0xd5);
  writecommand(0x70);
  writecommand(0x81);
  writecommand(0x53);
  writecommand(0xd9);
  writecommand(0x22);
  writecommand(0x20);
  writecommand(0x02);
  writecommand(0xdb);
  writecommand(0x3c);
  writecommand(0xad);
  writecommand(0x8e);
  writecommand(0xa4);
  writecommand(0xa6);
  writecommand(0xb0);		//LCD 초기화시 스타트 위치 지정
  writecommand(0x00);		//
  writecommand(0x40);		//
  //
  writecommand(0xaf);		
}
