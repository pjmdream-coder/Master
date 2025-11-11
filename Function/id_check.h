#define lock_timer0 3
#define lock_timer1 3
#define lock_timer2 6



unsigned int id_check(unsigned int *key_scan_buf, unsigned int menu);
unsigned int id_result(unsigned int result, unsigned int menu);
unsigned int edit_master(unsigned int *key_scan_buf);
void edit_id(unsigned int *key_scan_buf, unsigned int result, unsigned int all_del_mode);
void edit_rfid(unsigned int *key_scan_buf, unsigned int result);
unsigned int lock_count_add(unsigned int count);

