#define	sbi(x,y)	(x |= 1<<y)		// x |= _BV(y)
#define cbi(x,y)	(x &= ~(1<<y))	// x &= ~(_BV(y)

#define set_C86		  //PORTD_Bit5=1;//sbi(PORTC, 0)	// 6800 type 
#define	clr_C86		  // PORTD_Bit5=1;//cbi(PORTC, 0)	// 8080 type

#define set_PS		 // PORTD_Bit5=1;//sbi(PORTC, 1)	// parllel mode
#define clr_PS		 // PORTD_Bit5=1;//cbi(PORTC, 1)	// serial mode

#define set_RD		  //PORTD_Bit5=1;//sbi(PORTC, 3)	// RD = 1 
#define clr_RD		  //PORTD_Bit5=1;//cbi(PORTC, 3)	// RD = 0 : Low active

#define set_WR		  PORTB_Bit7=1;//sbi(PORTC, 4)	// WR = 1 
#define clr_WR		  PORTB_Bit7=0;//cbi(PORTC, 4)	// WR = 0 : Low active

#define set_RS		  PORTD_Bit3=1;//sbi(PORTC, 5)	// RS = 1 : data
#define clr_RS		  PORTD_Bit3=0;//cbi(PORTC, 5)	// RS = 0 : command

#define set_A0		  PORTB_Bit6=1;//sbi(PORTC, 5)	// A0(CD) = 1 -> data
#define clr_A0		  PORTB_Bit6=0;//cbi(PORTC, 5)	// A0(CD) = 0 -> command

#define set_RES		  //PORTD_Bit5=1;//sbi(PORTC, 6)	// RESET = 1 
#define clr_RES		  //PORTD_Bit5=1;//cbi(PORTC, 6)	// RESET = 0 : Low active

#define set_CS		  PORTB_Bit5=1;//sbi(PORTC, 7)	// CS = 1 
#define clr_CS		  PORTB_Bit5=0;//cbi(PORTC, 7)	// CS = 0 : Low active

#define BUSY           0x80    
#define GLCD_DISPLAY_ON		  0xAF
#define GLCD_DISPLAY_OFF	  0xAE
#define GLCD_START_LINE		  0x40	// 0x40 ~ 0x7F
#define GLCD_PAGE_ADDRESS	  0xB0	// 0xB0 ~ 0xB8
#define GLCD_COLUMN_ADDRESS_LO	  0x00	// 0x00 ~ 0x0F
#define GLCD_COLUMN_ADDRESS_HI	  0x10	// 0x10 ~ 0x1F

#define	GLCD_ADC_SELECT_NORMAL	0xA0
#define GLCD_HORIZONTAL_NORMAL	0xA0
#define	GLCD_ADC_SELECT_REVERSE	0xA1
#define GLCD_HORIZONTAL_REVERSE	0xA1

#define GLCD_DISPLAY_NORMAL		0xA6
#define GLCD_DISPLAY_INVERSE	0xA7
#define GLCD_ALL_POINT_OFF		0xA4
#define GLCD_ALL_POINT_ON		0xA5

#define GLCD_BIAS_1OF9			0xA2
#define GLCD_BIAS_1OF7			0xA3

#define GLCD_R_M_W_MODE			0xE0
#define GLCD_R_M_W_MODE_END		0xEE

#define GLCD_RESET				0xE2
#define GLCD_VERTICAL_NORMAL	0xC0
#define	GLCD_C_O_M_NORMAL		0xC0	// Common Output Mode Normal Direction
#define GLCD_VERTICAL_REVERSE	0xC8
#define	GLCD_C_O_M_REVERSE		0xC8	// Common Output Mode Reverse Direction

#define GLCD_ALL_POWER_OFF		0x28	// Booster, Voltage regulator, Voltage follower OFF
#define GLCD_ALL_POWER_ON		0x2F	// Booster, Voltage regulator, Voltage follower ON
#define GLCD_V5_VOLTAGE_RATIO	0x20	// V5 voltage regulator : 0x20 ~ 0x27
#define GLCD_CONTRAST			0x81	// 0x01 ~ 0x3F

#define GLCD_STATUS_BUSY		0x80
#define GLCD_STATUS_ADC			0x40
#define GLCD_STATUS_ON_OFF		0x20
#define GLCD_STATUS_RESET		0x10

#define HIGH 1 
#define LOW 0 
#define BLACK 0x01 
#define WHITE 0x00

#define	sbi(x,y)	(x |= 1<<y)
#define cbi(x,y)	(x &= ~(1<<y))

void write_c(unsigned char cmd);
void write_d(unsigned char dat);
void nop(void);
void sw_reset(void);
unsigned char busy_check();
void clear_lcd(void);
void lcd_init(void);
void oled_init(void);
void lcd_byte(unsigned char ch);
void lcd_graphic(unsigned char ch);
void lcd_gotoxy(unsigned char x, unsigned char y);
void display_str(unsigned char arr[]);
void display_graphicstr(unsigned char arr[]);
void lcd_squre(unsigned int x_po, unsigned int y_po, unsigned char ch);
void display_squre(unsigned int x_po, unsigned int y_po, unsigned char arr[]);
void display_lock_logo(void);
void display_logo(void);
void lcd_squre2(unsigned int x_po, unsigned int y_po, unsigned char ch);
void display_squre2(unsigned int x_po, unsigned int y_po, unsigned char arr[]);
