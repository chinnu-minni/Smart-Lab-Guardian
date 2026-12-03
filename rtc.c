#include<LPC21xx.h>             // Header file for accessing LPC21XX hardware registers
#include "rtc.h"                 // Header file for RTC function declarations
#include "rtc_defines.h"         // Header file for RTC register and bit definitions
#include "types.h"               // Header file for user-defined data types
#include "lcd.h"                 // Header file for LCD interfacing functions
#include "lcd_defines.h"         // Header file for LCD command definitions

#define LPC2129 0                 // Defines LPC2129 controller value as 0
#define LPC2148 1                 // Defines LPC2148 controller value as 1
#define CPU LPC2148               // Selects LPC2148 as the target controller

char week[][4] = {"SUN","MON","TUE","WED","THU","FRI","SAT"}; // Stores the names of seven days in a character array

enum days{SUN,MON,TUE,WED,THU,FRI,SAT}; // Defines numerical values for the days of the week

void RTC_Init(void)               // Function to initialize the Real-Time Clock
{
    CCR = RTC_RESET;              // Resets the RTC control register

    #if (CPU == LPC2129)          // Checks whether the selected controller is LPC2129
    PREINT = PREINT_VAL;          // Loads the integer part of the prescaler value
    PREFRAC = PREFRAC_VAL;        // Loads the fractional part of the prescaler value
    CCR = RTC_ENABLE;             // Enables the RTC
    #elif (CPU == LPC2148)        // Checks whether the selected controller is LPC2148
    CCR = RTC_ENABLE | RTC_CLKSRC; // Enables RTC and selects the RTC clock source
    #endif                        // Ends the controller selection condition
}

void GetRTCTimeInfo(s32 *hour, s32 *minute, s32 *second) // Function to read RTC time
{
    *hour = HOUR;                 // Reads hours from RTC and stores through the pointer
    *minute = MIN;                // Reads minutes from RTC and stores through the pointer
    *second = SEC;                // Reads seconds from RTC and stores through the pointer
}

void DisplayRTCTime(u32 hour, u32 minute, u32 second) // Function to display RTC time on LCD
{
    CmdLCD(GOTO_LINE1_POS0);      // Moves LCD cursor to the beginning of the first line
    CharLCD((hour/10)+48);        // Displays the tens digit of hours
    CharLCD((hour%10)+48);        // Displays the units digit of hours
    CharLCD(':');                 // Displays colon separator
    CharLCD((minute/10)+0x30);    // Displays the tens digit of minutes
    CharLCD((minute%10)+0x30);    // Displays the units digit of minutes
    CharLCD(':');                 // Displays colon separator
    CharLCD((second/10)+'0');     // Displays the tens digit of seconds
    CharLCD((second%10)+'0');     // Displays the units digit of seconds
}

void GetRTCDateInfo(s32 *date, s32 *month, s32 *year) // Function to read RTC date
{
    *date = DOM;                  // Reads date from RTC and stores through the pointer
    *month = MONTH;               // Reads month from RTC and stores through the pointer
    *year = YEAR;                 // Reads year from RTC and stores through the pointer
}

void DisplayRTCDate(u32 date, u32 month, u32 year) // Function to display RTC date on LCD
{
    CmdLCD(GOTO_LINE2_POS0);      // Moves LCD cursor to the beginning of the second line
    CharLCD((date/10)+48);        // Displays the tens digit of the date
    CharLCD((date%10)+48);        // Displays the units digit of the date
    CharLCD('/');                 // Displays date separator
    CharLCD((month/10)+0x30);     // Displays the tens digit of the month
    CharLCD((month%10)+0x30);     // Displays the units digit of the month
    CharLCD('/');                 // Displays date separator
    u32LCD(year);                 // Displays the complete year on LCD
}

void SetRTCTimeInfo(u32 hour, u32 minute, u32 second) // Function to set RTC time
{
    HOUR = hour;                  // Sets the hours in RTC
    MIN = minute;                 // Sets the minutes in RTC
    SEC = second;                 // Sets the seconds in RTC
}

void SetRTCDateInfo(u32 date, u32 month, u32 year) // Function to set RTC date
{
    DOM = date;                   // Sets the date in RTC
    MONTH = month;                // Sets the month in RTC
    YEAR = year;                  // Sets the year in RTC
}

void GetRTCDay(s32 *day)          // Function to read the current day of the week
{
    *day = DOW;                   // Reads day of the week from RTC and stores through the pointer
}

void DisplayRTCDay(u32 day)       // Function to display the day of the week on LCD
{
    CmdLCD(GOTO_LINE1_POS0+11);   // Moves cursor to position 11 of the first LCD line
    //StrLCD((s8 *)week[day]);    // Alternative method to display the day name
    StrLCD((s8 *)week[day]);      // Displays the corresponding day name from the week array
}

void SetRTCDay(u32 day)           // Function to set the day of the week
{
    DOW = day;                    // Writes the selected day into the RTC day-of-week register
}