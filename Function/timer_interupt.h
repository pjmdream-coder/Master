// timer 0 : 키 입력 시간으로 사용
// 외부 인터럽트는 5번 사용

//-------------- timer 0 define -----------------------

#define FOC0  7             // 강제 출력 비교 설정
#define WGM01 6             // 파형 발생 모드 설정 0
#define COM01 5             // 출력 모드 설정 1
#define COM00 4             // 출력 모드 설정 0
#define WGM00 3             // 파형 발생 모드 설정 1
#define CS02  2             // 분주비 결정 
#define CS01  1             // 분주비 결정 
#define CS00  0             // 분주비 결정 

//-------------- timer 2 define -----------------------

#define FOC2  7             // 강제 출력 비교 설정
#define WGM21 6             // 파형 발생 모드 설정 0
#define COM21 5             // 출력 모드 설정 1
#define COM20 4             // 출력 모드 설정 0
#define WGM20 3             // 파형 발생 모드 설정 1
#define CS22  2             // 분주비 결정 
#define CS21  1             // 분주비 결정 
#define CS20  0             // 분주비 결정 

//-------------- TIMSK define -------------------------

#define OCIE2  7             // 타이머/카운터 2 출력 비교 인터럽트 허가 비트
#define TOIE2  6             // 타이머/카운터 2 오버플로우 인터럽트 허가 비트
#define TICIE1 5             // 타이머/카운터 1 입력 캡쳐 인터럽트 허가 비트
#define OCIE1A 4             // 타이머/카운터 1 출력 비교 A 일치 인터럽트 허가
#define OCIE1B 3             // 타이머/카운터 1 출력 비교 B 일치 인터럽트 허가
#define TOIE1  2             // 타이머/카운터 1 오버플로우 인터럽트 허가 비트
#define OCIE0  1             // 타이머/카운터 0 출력 비교 인터럽트 허가 비트
#define TOIE0  0             // 타이머/카운터 0 오버플로우 인터럽트 허가 비트

//-------------- EIMSK define -------------------------

#define INT7   7             // 외부 인터럽트 7 허가
#define INT6   6             // 외부 인터럽트 6 허가
#define INT5   5             // 외부 인터럽트 5 허가
#define INT4   4             // 외부 인터럽트 4 허가
#define INT3   3             // 외부 인터럽트 3 허가
#define INT2   2             // 외부 인터럽트 2 허가
#define INT1   1             // 외부 인터럽트 1 허가
#define INT0   0             // 외부 인터럽트 0 허가

//-------------- EICRA define -------------------------
#define ISC31  7             // 인터럽트 3 트리거 1
#define ISC30  6             // 인터럽트 3 트리거 0
#define ISC21  5             // 인터럽트 2 트리거 1
#define ISC20  4             // 인터럽트 2 트리거 0
#define ISC11  3             // 인터럽트 1 트리거 1
#define ISC10  2             // 인터럽트 1 트리거 0
#define ISC01  1             // 인터럽트 0 트리거 1
#define ISC00  0             // 인터럽트 0 트리거 0

//-------------- EICRA define -------------------------
#define ISC71  7             // 인터럽트 7 트리거 1
#define ISC70  6             // 인터럽트 7 트리거 0
#define ISC61  5             // 인터럽트 6 트리거 1
#define ISC60  4             // 인터럽트 6 트리거 0
#define ISC51  3             // 인터럽트 5 트리거 1
#define ISC50  2             // 인터럽트 5 트리거 0
#define ISC41  1             // 인터럽트 4 트리거 1
#define ISC40  0             // 인터럽트 4 트리거 0


void timer_init();
#pragma vector=TIMER0_OVF_vect
__interrupt void TIMER0_OVF_interrupt(void);
void timer0_start();

void ex_int_init(void);
void ex_int_cut(void);

#pragma vector=INT5_vect
__interrupt void INT5E(void);
