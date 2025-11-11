#include "..\deviceIO.h"

#define F_CPU 8000000UL    
#define BAUDRATE0 9600UL 
#define BAUD0 ((F_CPU / (16UL * BAUDRATE0 )) - 1)   //set baud rate 

#define BAUDRATE1 9600UL 
#define BAUD1 ((F_CPU / (16UL * BAUDRATE1 )) - 1)   //set baud rate 

#define outp(val, port) port = val 

typedef unsigned char TEXT;
 
void serial_init(void);
int putchar0(int outchar);
int putchar1(int outchar);
void TxChar0(TEXT ch);
void TxString0(const char *Str);
void TxChar1(TEXT ch);
void TxString1(const char *Str);
int getchar0(void);
int getchar1(void);       
unsigned char hex2asc(unsigned char num);
unsigned char asc2hex(unsigned char asc);
int hex2dec(int ch);
void uart0_printf(const char* pstr, ...);
void uart1_printf(const char* pstr, ...);  
static void put_one_char(char c, void *dummy);
static void put_one_char1(char c, void *dummy);
int Dprintf (const char *format, ...);
int Dprintf1 (const char *format, ...);
