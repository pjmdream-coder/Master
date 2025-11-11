#define bettery_high    450
#define bettery_middle  400
#define bettery_low     350

void logo_frame();
void box_frame();
void box_frame2();
void password_frame();
void masterpassword_frame();
void menu_frame();
void window_frame(unsigned int iden);
void idsearch_frame1();
void idsearch_frame2();
void version_frame1();
void version_frame2(unsigned int version);
unsigned int version_frame3(unsigned int i);
void battery_frame1();
void battery_frame2(unsigned int adc_result);
void credits_frame();
void timer_set_frame();
void fire_set_frame();
void edit_master_frame();
void edit_id_frame();
unsigned int edit_id_frame2(unsigned int result);
void edit_tag_frame();
unsigned edit_tag_frame2(unsigned int result);
void timer_frame();
void fire_frame();
void open_frame();
void close_frame();
void lock_count_frame(unsigned int k);
unsigned int door_control(unsigned int result);

