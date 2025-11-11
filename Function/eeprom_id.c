#include <iom128.h>
#include <inavr.h>
#include "..\deviceIO.h"
#include "eeprom_id.h"

void eeprom_ex_init()
{
  TWBR = (1<<TWBR4) | (1<<TWBR1);          // 0x12 : 00 01 00 10
  TWSR = 0x00; 
} 

void eeprom_ex_cut()
{
  TWBR = 0x00;
  TWSR = 0x00; 
} 

void write_eeprom_in(U8 addr, U8 data)
{
  while((EECR & 0x02) == 0x02);
  EEAR = addr;
  EEDR = data;
  EECR |= 0x04;
  EECR |= 0x02;
} 

void idwrite_in(U8 barpoint,U8 idwant[10])
{
  unsigned int bar = 0x0000;
  unsigned int baradd;
  unsigned int pp[10];
  unsigned int i;
  for(i=0;i<10;i++) { pp[i] = idwant[i]; }
  baradd = bar+(barpoint*10);
  for(i=0;i<10;i++) { write_eeprom_in(baradd++,pp[i]); }        
}       

unsigned char read_eeprom_in(U8 addr)
{
  while((EECR & 0x02) == 0x02);
  EEAR = addr;
  EECR |= 0x01;
  return EEDR;
}

void idread_in(U8 barpoint,U8 idwant[10])
{
  unsigned int bar = 0x0000;
  unsigned int baradd;
  unsigned int i;        
  baradd = bar+(barpoint*10);
  for(i=0;i<10;i++) { idwant[i] = read_eeprom_in(baradd++); }        
}

void write_eeprom_ex(unsigned long addr, unsigned int dat)
{
  TWCR = 0xa4;
  while(((TWCR & 0x80) == 0x00) || ((TWSR & 0xf8) != 0x08));
        
  TWDR = 0xa0;
  TWCR = 0x84;
  while(((TWCR & 0x80) == 0x00) || ((TWSR & 0xf8) != 0x18));
        
  TWDR = (addr/256);
  TWCR = 0x84;
  while(((TWCR & 0x80) == 0x00) || ((TWSR & 0xf8) != 0x28));   
        
  TWDR = (addr%256);
  TWCR = 0x84;
  while(((TWCR & 0x80) == 0x00) || ((TWSR & 0xf8) != 0x28));               
        
  TWDR = dat;
  TWCR = 0x84;
  while(((TWCR & 0x80) == 0x00) || ((TWSR & 0xf8) != 0x28));
        
  TWCR = 0x94;
  __delay_cycles(30000);
} 

void idwrite_ex(unsigned long barpoint,unsigned int idwant[10])
{
  unsigned long bar = 0;
  unsigned long baradd =0;
  unsigned int pp[10];
  unsigned int i;
  for(i=0;i<10;i++) { pp[i] = idwant[i]; }
  baradd = bar+(barpoint*10);
  for(i=0;i<10;i++)
  {
    write_eeprom_ex(baradd++,pp[i]);
  }        
}

unsigned char read_eeprom_ex(unsigned long addr)
{
  unsigned char dat;
  TWCR = 0xa4;
  while(((TWCR & 0x80) == 0x00) || ((TWSR & 0xf8) != 0x08));

  TWDR = 0xa0;
  TWCR = 0x84;
  while(((TWCR & 0x80) == 0x00) || ((TWSR & 0xf8) != 0x18));
        
  TWDR = (addr/256);
  TWCR = 0x84;
  while(((TWCR & 0x80) == 0x00) || ((TWSR & 0xf8) != 0x28));
        
  TWDR = (addr%256);
  TWCR = 0x84;
  while(((TWCR & 0x80) == 0x00) || ((TWSR & 0xf8) != 0x28));        
        
  TWCR = 0xa4;
  while(((TWCR & 0x80) == 0x00) || ((TWSR & 0xf8) != 0x10));
        
  TWDR = 0xa1;
  TWCR = 0x84;
  while(((TWCR & 0x80) == 0x00) || ((TWSR & 0xf8) != 0x40));
        
  TWCR = 0x84;
  while(((TWCR & 0x80) == 0x00) || ((TWSR & 0xf8) != 0x58));
        
  dat = TWDR;
  TWCR = 0x94;
  return dat;
}

void idread_ex(unsigned long barpoint,unsigned int idwant[10])
{
  unsigned long bar = 0;
  unsigned long baradd =0;
  unsigned int i;
  baradd = bar+(barpoint*10);        
  for(i=0;i<10;i++)
  {
    idwant[i] = read_eeprom_ex(baradd++);
  }        
}


