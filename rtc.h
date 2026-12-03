#include "types.h"                   // Header file for user-defined data types

void RTC_Init(void);                 // Function declaration to initialize the RTC
void GetRTCTimeInfo(s32 *,s32 *,s32 *); // Function declaration to read hours, minutes and seconds
void DisplayRTCTime(u32,u32,u32);    // Function declaration to display hours, minutes and seconds on LCD

void GetRTCDateInfo(s32 *,s32 *,s32 *); // Function declaration to read date, month and year
void DisplayRTCDate(u32,u32,u32);    // Function declaration to display date, month and year on LCD

void SetRTCTimeInfo(u32,u32,u32);    // Function declaration to set hours, minutes and seconds
void SetRTCDateInfo(u32,u32,u32);    // Function declaration to set date, month and year

void GetRTCDay(s32 *);               // Function declaration to read the current day of the week
void DisplayRTCDay(u32);             // Function declaration to display the day of the week on LCD
void SetRTCDay(u32);                 // Function declaration to set the day of the week