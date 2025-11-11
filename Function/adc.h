/*********************************************************************************

  adc_init()               : adc 초기화 함수
  adc_start(a)             : adc의 값을 a 저정한다.
  adc_display(a)           : adc의 값을 로고 밑에 출력한다
  adc_warning_display(a)   : adc의 값이 ref_v 밑일 경우 경고한다.

**********************************************************************************/   

//-------------------- ADMUX ----------------------------
#define REFS1         7            // Voltage Reference select bit 1
#define REFS0         6            // Voltage Reference select bit 0 
#define ADLAR         5            // ADC Left Adjust Result bit
#define MUX4          4            // Analog Channel and Gain Selection bit 4

#define MUX3          3            // Analog Channel and Gain Selection bit 3 
#define MUX2          2            // Analog Channel and Gain Selection bit 2
#define MUX1          1            // Analog Channel and Gain Selection bit 1
#define MUX0          0            // Analog Channel and Gain Selection bit 0

//-------------------- ADCSR ----------------------------
#define ADEN          7            // ADC Enable bit
#define ADSC          6            // ADC start Conversion bit
#define ADFR          5            // ADC Free Running Select bit
#define ADIF          4            // ADC Interrupt Flag bit

#define ADIE          3            // ADC Interrupt Enable bit
#define ADPS2         2            // ADC Prescaler Select bit 2
#define ADPS1         1            // ADC Prescaler Select bit 1
#define ADPS0         0            // ADC Prescaler Select bit 0

//-------------------- User define ----------------------
#define ref_v       460           // battery check alarm refference volatage


//-------------------- List of Functions ----------------

void adc_init();
unsigned int adc_start(unsigned int adc_result_1);
void adc_display(unsigned int adc_result);
U8 adc_warning_display(unsigned int adc_result);
