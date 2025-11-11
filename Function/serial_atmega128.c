#include "..\deviceIO.h"
#include "serial_atmega128.h"
 
void serial_init(void)
{       
        UCSR0A = 0;
        UCSR0B = 0x18;
        UCSR0C = 0x06;        
        
        UBRR0H = (unsigned char)(BAUD0>>8);
        UBRR0L = (unsigned char)BAUD0;               // baud rate 9600
        
        UCSR1A = 0;
        UCSR1B = 0x18;          
        UCSR1C = 0x06;                
        
        UBRR1H = (unsigned char)(BAUD1>>8);
        UBRR1L = (unsigned char)BAUD1;                // baud rate 9600

		UCSR0B=0x18|0x80;   // Receive enable, Transmitte enable//  add jm

	 __enable_interrupt();
}
        
int putchar0(int outchar)
{
  while(!(UCSR0A & 0x20));
  UDR0 = outchar;
  return ( outchar );
}

int putchar1(int outchar)
{
  while(!(UCSR1A & 0x20));
  UDR1 = outchar;
  return ( outchar );
}

void TxChar0(TEXT ch){
  while((UCSR0A & 0x20) == 0);
  outp(ch, UDR0);}

void TxString0(const char *Str){
  while(*Str) { TxChar0(*Str++); }}        

void TxChar1(TEXT ch){
  while((UCSR1A & 0x20) == 0);
  outp(ch, UDR1);}

void TxString1(const char *Str){
  while(*Str) { TxChar1(*Str++); }}                        

int getchar0(void)
{
  int inchar;
  while(!(UCSR0A & 0x80));
  inchar = UDR0;
  return ( inchar );
}        
        
int getchar1(void)
{
  int inchar;
  while(!(UCSR1A & 0x80));
  inchar = UDR1;
  return ( inchar );
}
        
unsigned char hex2asc(unsigned char num)    // 헥사값을 아스키코드로 바꾼다.
{
  if(num>=10) return(num+'A'-10);
  else return(num+'0');
}   

unsigned char asc2hex(unsigned char asc)    // 아스키코드를 헥사값으로 바꾼다.
{        
  if ((asc >= '0') && (asc <='9')) return (asc - '0');
  else if ((asc >= 'A') && (asc <='F')) return ((asc - 'A')+10);
  else if ((asc >= 'a') && (asc <='f')) return ((asc - 'a')+10);
  else return(0xff);
}

int hex2dec(int ch)                         // 16진수를 10진수로
{
  if(ch >= '0' && ch <= '9') return (int)(ch - '0');
  if(ch >= 'A' && ch <= 'F') return (int)(ch - 'A' + 10);
  if(ch >= 'a' && ch <= 'f') return (int)(ch - 'a' + 10);
  return 0;
}           

void uart0_printf(const char* pstr, ...)  
{ 
    int parse_mode = 0; 
    const size_t total_length = strlen(pstr);     
    int i;

    va_list ap; 
    va_start(ap, pstr); 
    
    for(i = 0; i < total_length; ++i) { 
      if(parse_mode) { 
          if(pstr[i] == 'd') { 
            const int n = va_arg(ap, const int); 
   
          } 
          else if(pstr[i] == 's') { 
            const char* ps = va_arg(ap, const char*); 
            TxString0(ps);  
          } 
          else if(pstr[i] == 'c') { 
            const char c = va_arg(ap, const char); 
            TxChar0(c);  
          }
          else { 
            TxChar0('%');
            TxChar0(pstr[i]); 
          } 
          parse_mode = 0;    
      } 
      else { 
          if(pstr[i] == '%') { 
            parse_mode = 1; 
          }        
          else { 
            TxChar0(pstr[i]); 
          } 
      } 
    } 

    va_end(ap); 

    return; 
} 

void uart1_printf(const char* pstr, ...)  
{ 
    int parse_mode = 0; 
    const size_t total_length = strlen(pstr);     
    int i;

    va_list ap; 
    va_start(ap, pstr); 
    
    for(i = 0; i < total_length; ++i) { 
      if(parse_mode) { 
          if(pstr[i] == 'd') { 
            const int n = va_arg(ap, const int); 
   
          } 
          else if(pstr[i] == 's') { 
            const char* ps = va_arg(ap, const char*); 
            TxString1(ps);  
          } 
          else if(pstr[i] == 'c') { 
            const char c = va_arg(ap, const char); 
            TxChar1(c);  
          }
          else { 
            TxChar1('%');
            TxChar1(pstr[i]); 
          } 
          parse_mode = 0;    
      } 
      else { 
          if(pstr[i] == '%') { 
            parse_mode = 1; 
          }        
          else { 
            TxChar1(pstr[i]); 
          } 
      } 
    } 

    va_end(ap); 

    return; 
} 
static void put_one_char(char c, void *dummy)
{
    putchar0(c);
    if(c=='\n') putchar0('\r');
    (void)dummy;  
}
static void put_one_char1(char c, void *dummy)
{
    putchar0(c);
    if(c=='\n') putchar0('\r');
    (void)dummy;  
}

int Dprintf (const char *format, ...)
{
    va_list ap;
    int nr_of_chars;

    va_start (ap, format);	    /* Variable argument begin */
    nr_of_chars = _formatted_write (format, put_one_char, (void *) 0, ap);
    va_end (ap);		        /* Variable argument end */
    return (nr_of_chars);	    /* According to ANSI */
}
int Dprintf1 (const char *format, ...)
{
    va_list ap;
    int nr_of_chars;

    va_start (ap, format);	    /* Variable argument begin */
    nr_of_chars = _formatted_write (format, put_one_char1, (void *) 0, ap);
    va_end (ap);		        /* Variable argument end */
    return (nr_of_chars);	    /* According to ANSI */
}


