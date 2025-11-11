#if 1
  #define  sw1   0x11        // '1'
  #define  sw2   0x21        // '2'
  #define  sw3   0x41        // '3'
  #define  sw4   0x12        // '4'
  #define  sw5   0x22        // '5'
  #define  sw6   0x42        // '6'
  #define  sw7   0x14        // '7'
  #define  sw8   0x24        // '8'
  #define  sw9   0x44        // '9'
  #define  sw10  0x18        // '0'
  #define  sw11  0x28        // '*'
  #define  sw12  0x48        // '#'
  #define  sw13  0x58        // ' '
  #define config_mode   PINA == 0xA1    // * + #
  
#endif

#if 0
  #define	sw0       PINA == 0x01
  #define	sw1	  PINA == 0x07
  #define	sw2	  PINA == 0x0B
  #define	sw3	  PINA == 0x13
  #define	sw4	  PINA == 0x23
  #define	sw5	  PINA == 0x43
  #define	sw6	  PINA == 0x83
  #define	sw7	  PINA == 0x05
  #define	sw8	  PINA == 0x09
  #define	sw9	  PINA == 0x11
  #define	sw10	  PINA == 0x41
  #define	sw11	  PINA == 0x21    // *
  #define	sw12	  PINA == 0x81    // #
  
  U16 keyscan(U16 key_buf);
#endif

unsigned int keyscan(unsigned int key_buf);
void keynone();
void keynone2();
unsigned int keyprocess(unsigned int key, unsigned int count,unsigned int menu);
unsigned int key_menu(unsigned int count, unsigned int menu_sel);
