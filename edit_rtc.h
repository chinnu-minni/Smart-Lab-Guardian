// Function declaration for editing RTC time
void RTC_edit(void);

// Function declaration for editing laboratory start and end times
void Lab_time_edit(u32 *st_hour,u32 *st_min,u32 *en_hour,u32 *en_min);

// Function declaration for editing laboratory start time
void starttime_edit(u32 *st_hour,u32 *st_min);

// Function declaration for editing laboratory end time
void endtime_edit(u32 *en_hour,u32 *en_min);

// Function declaration for displaying laboratory start time
void display_starttime(void);

// Function declaration for displaying laboratory end time
void display_endtime(void);

// Function declaration for checking laboratory time boundary
int time_boundary_check(void);

// Function declaration for displaying the main menu
void menu(void);

// Function declaration for initializing external interrupts
void Init_interrupt(void);


int time_boundary_check(void);

// Function declaration for checking the entered password
int check_pwd(void);

