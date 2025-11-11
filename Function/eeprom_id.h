//--------------------- TWBR define ----------------------------
#define TWBR7            7        // TWI Bit Rate Register 7
#define TWBR6            6        // TWI Bit Rate Register 6
#define TWBR5            5        // TWI Bit Rate Register 5
#define TWBR4            4        // TWI Bit Rate Register 4
 
#define TWBR3            3        // TWI Bit Rate Register 3
#define TWBR2            2        // TWI Bit Rate Register 2
#define TWBR1            1        // TWI Bit Rate Register 1
#define TWBR0            0        // TWI Bit Rate Register 0

//--------------------- TWCR define ----------------------------
#define TWINT            7        // TWI Interrupt Flag bit
#define TWEA             6        // TWI Enable Acknowledge bit
#define TWSTA            5        // TWI Start Condition bit
#define TWSTO            4        // TWI Stop Condition bit
 
#define TWWC             3        // TWI Write Collision Flag bit
#define TWEN             2        // TWI Enable bit
#define TWCRNONE         1        // TWI Reserved bit
#define TWIE             0        // TWI Interrupt Eable bit

//--------------------- TWSR define ----------------------------
#define TWS7             7        // TWI Status bit
#define TWS6             6        // TWI Status bit
#define TWS5             5        // TWI Status bit
#define TWS4             4        // TWI Status bit
 
#define TWS3             3        // TWI Status bit
#define TWS2             2        // TWI Reserved bit
#define TWS1             1        // TWI Prescaler bit 1 
#define TWS0             0        // TWI Prescaler bit 0

//--------------------- TWDR define ----------------------------
#define TWD7             7        // TWI Data Register 7
#define TWD6             6        // TWI Data Register 6
#define TWD5             5        // TWI Data Register 5
#define TWD4             4        // TWI Data Register 4
 
#define TWD3             3        // TWI Data Register 3
#define TND2             2        // TWI Data Register 2
#define TWD1             1        // TWI Data Register 1
#define TWD0             0        // TWI Data Register 0

//--------------------- Memory address define ------------------
#define eeprom_mas_start  0
#define eeprom_mas_end    1
#define eeprom_id_start   3
#define eeprom_id_end     100
#define eeprom_tag_start  3
#define eeprom_tag_end    100
#define version_config    2


//------------- List of Functions -------------
void eeprom_ex_init();
void eeprom_ex_cut();

// ------------ 내부 롬 함수 ------------------
void write_eeprom_in(U8 addr,U8 data);
void idwrite_in(U8 barpoint,U8 idwant[10]);
unsigned char read_eeprom_in(U8 addr);
void idread_in(U8 barpoint,U8 idwant[10]);

// ------------ 외부 롬 함수 ------------------
void write_eeprom_ex(unsigned long addr, unsigned int dat);
void idwrite_ex(unsigned long barpoint,unsigned int idwant[10]);
unsigned char read_eeprom_ex(unsigned long addr);
void idread_ex(unsigned long barpoint,unsigned int idwant[10]);

// ------------ 버전 쓰기 ---------------------
