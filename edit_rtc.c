#include<LPC21XX.H>
#include "types.h"
#include "defines.h"
#include "kpm_defines.h"
#include "lcd.h"
#include "lcd_new.h"
#include "delay.h"
#include "rtc.h"
#include "kpm.h"
// Function declarations
void RTC_edit(void);
void Lab_time_edit(u32 *st_hour,u32 *st_min,u32 *en_hour,u32 *en_min);
void starttime_edit(u32 *st_hour,u32 *st_min);
void endtime_edit(u32 *en_hour,u32 *en_min);
void display_starttime(void);
void display_endtime(void);
int time_boundary_check(void);

// Accessing RTC variables declared in another file
extern s32 hour,min,sec,date,month,year,day;

// Default laboratory start and end times
u32 st_hour=9,st_min=0,en_hour=18,en_min=0;

void RTC_edit(void)
{
 // Variables to store RTC time and keypad option
  u32 user_hour=0,user_min=0,user_sec=0;
    u32 op=0;
    u8 lastKey;

    // Read existing RTC time
    GetRTCTimeInfo(&user_hour,&user_min,&user_sec);

    while(1)
    {
// Display RTC editing menu
        CmdLCD(CLEAR_LCD);
        CmdLCD(GOTO_LINE1_POS0);
        StrLCD("1.HH 2.MM");

        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("3.SS 4.EXIT");

         // Read keypad option
		op=KeyScan();
// Convert ASCII value into integer
        op=op-48;

        switch(op)
        {
            case 1:
// Edit RTC hour
                user_hour=0;

                CmdLCD(CLEAR_LCD);
                CmdLCD(GOTO_LINE1_POS0);
                StrLCD("Enter hour:");

                CmdLCD(GOTO_LINE2_POS0);
                ReadNum2(&user_hour,&lastKey);
// Validate hour range (0-23)
                if(user_hour<=23)
                    SetRTCTimeInfo(user_hour,user_min,user_sec);
                else
                {
 // Display error for invalid hour
                    CmdLCD(CLEAR_LCD);
                    StrLCD("Invalid hour");
                    delay_ms(1000);
                }
                break;

            case 2:
// Edit RTC minutes
                user_min=0;

                CmdLCD(CLEAR_LCD);
                CmdLCD(GOTO_LINE1_POS0);
                StrLCD("Enter minute:");

                CmdLCD(GOTO_LINE2_POS0);
                ReadNum2(&user_min,&lastKey);
// Validate minute range (0-59)
                if(user_min<=59)
                    SetRTCTimeInfo(user_hour,user_min,user_sec);
                else
                {
// Display error for invalid minute
                    CmdLCD(CLEAR_LCD);
                    StrLCD("Invalid minute");
                    delay_ms(1000);
                }
                break;

            case 3:
 // Edit RTC seconds
                user_sec=0;

                CmdLCD(CLEAR_LCD);
                CmdLCD(GOTO_LINE1_POS0);
                StrLCD("Enter second:");

                CmdLCD(GOTO_LINE2_POS0);
                ReadNum2(&user_sec,&lastKey);
// Validate second range (0-59)
                if(user_sec<=59)
                    SetRTCTimeInfo(user_hour,user_min,user_sec);
                else
                {
// Display error for invalid second
                    CmdLCD(CLEAR_LCD);
                    StrLCD("Invalid second");
                    delay_ms(1000);
                }
                break;

            case 4:
// Read updated RTC time, date and day
			    GetRTCTimeInfo(&hour,&min,&sec);
                GetRTCDateInfo(&date,&month,&year);
                GetRTCDay(&day);
	 // Display updated RTC information
                CmdLCD(CLEAR_LCD);

                DisplayRTCTime(hour,min,sec);
                DisplayRTCDate(date,month,year);
                DisplayRTCDay(day);
				delay_s(2);
                return;

            default:
// Display error for invalid menu option
                CmdLCD(CLEAR_LCD);
                StrLCD("Invalid option");
                delay_ms(1000);
                break;
        }
    }
}
  
																						 

void Lab_time_edit(u32 *st_hour,u32 *st_min,u32 *en_hour,u32 *en_min)
{
// Variable to store keypad option
  u32 op=0;
  
LT:
// Display laboratory time editing men 
 CmdLCD(CLEAR_LCD);
  CmdLCD(GOTO_LINE1_POS0);
  StrLCD("1.Start Time");
   CmdLCD(GOTO_LINE2_POS0);
   StrLCD("2.End Time");
// Display exit option
  CmdLCD(GOTO_LINE1_POS0+13);
   StrLCD("3.Exit");
   //delay_s(2);
// Read and convert keypad option
  op=KeyScan();
  op=op-48;
 // CmdLCD(CLEAR_LCD);
  //CmdLCD(GOTO_LINE1_POS0);
  //StrLCD("Enter option:");
  //CmdLCD(GOTO_LINE2_POS0);
   
   if(op==1)
   {
// Call function to edit laboratory start time
    starttime_edit(st_hour,st_min);
// Return to laboratory time menu
	goto LT;
	}
   if(op==2)
	{
// Call function to edit laboratory end time
	 endtime_edit(en_hour,en_min);

	 //    goto LT;
	}
   if(op==3)
// Exit laboratory time editing menu
      return;
}
void starttime_edit(u32 *st_hour,u32 *st_min)
{
 // Variable to store last keypad key
  u8 lastKey;
  
sHOUR:
 // Display prompt to enter starting hour
 CmdLCD(CLEAR_LCD);
  CmdLCD(GOTO_LINE1_POS0);
  StrLCD("Edit ST Hour:");
  CmdLCD(GOTO_LINE2_POS0);
// Read starting hour
  ReadNum2(st_hour,&lastKey);
// Validate starting hour (0-23)
  if(*st_hour>23)
   {
// Display invalid hour message
     CmdLCD(CLEAR_LCD);
	 StrLCD("INVALID HOUR");
	 delay_s(1);
// Ask the user to enter hour again
	 goto sHOUR;
	}
  sMIN:
// Display prompt to enter starting minutes
  CmdLCD(CLEAR_LCD);
  CmdLCD(GOTO_LINE1_POS0);
  StrLCD("Edit ST Min:");
  CmdLCD(GOTO_LINE2_POS0);
    // Read starting minutes

  ReadNum2(st_min,&lastKey);
// Validate starting minutes (0-59)
  if(*st_min>59)
   {
// Display invalid minute message
     CmdLCD(CLEAR_LCD);
	 StrLCD("INVALID MIN");
	 delay_ms(1000);
// Ask the user to enter minutes again
	 goto sMIN;
	}
// Display updated starting time
  delay_s(1);
  display_starttime();
  delay_s(2);
  //Lab_time_edit(st_hour,st_min,en_hour,en_min);
}

void endtime_edit(u32 *en_hour,u32 *en_min)
{
// Variable to store last keypad key
  u8 lastKey;
  eHOUR:
// Display prompt to enter ending hour
  CmdLCD(CLEAR_LCD);
  CmdLCD(GOTO_LINE1_POS0);
  StrLCD("Edit EN Hour:");
  CmdLCD(GOTO_LINE2_POS0);
  // Read ending hour
  ReadNum2(en_hour,&lastKey);

 // Validate ending hour (0-23)
  if(*en_hour>23)
   {
// Display invalid hour message
     CmdLCD(CLEAR_LCD);
	 StrLCD("INVALID HOUR");
	 delay_ms(1000);
	 goto eHOUR;
	}
 eMIN:
// Display prompt to enter ending minutes
  CmdLCD(CLEAR_LCD);
  CmdLCD(GOTO_LINE1_POS0);
  StrLCD("Edit EN Min:");
  CmdLCD(GOTO_LINE2_POS0);
 // Read ending minutes
  ReadNum2(en_min,&lastKey);
// Validate ending minutes (0-59)
  if(*en_min>60)
   {
     CmdLCD(CLEAR_LCD);
	 StrLCD("INVALID MIN");
	 delay_ms(1000);
 // Ask the user to enter minutes again
	 goto eMIN;
	}
// Display updated ending time
  delay_s(1);
  display_endtime();
  delay_s(2);
 // Lab_time_edit(st_hour,st_min,en_hour,en_min);
}
// Function to display laboratory starting time
void display_starttime(void)
{
 CmdLCD(CLEAR_LCD);
// Display starting hour
 CmdLCD(GOTO_LINE1_POS0);
 u32LCD(st_hour);
// Display colon separator
 CmdLCD(GOTO_LINE1_POS0+2);
 CharLCD(':');
// Display starting minutes
  CmdLCD(GOTO_LINE1_POS0+3);
 u32LCD(st_min);
 }
// Function to display laboratory ending time
void display_endtime(void)
{
 CmdLCD(CLEAR_LCD);
// Display ending hour
  CmdLCD(GOTO_LINE1_POS0);
// Display colon separator

 u32LCD(en_hour);
  CmdLCD(GOTO_LINE1_POS0+2);
 CharLCD(':');
// Display ending minutes
  CmdLCD(GOTO_LINE1_POS0+3);
 u32LCD(en_min);
 }

// Function to check whether current time is within laboratory hours
int time_boundary_check(void)
{
// Check whether current hour is between start and end hours
  if(((HOUR>=st_hour) && (HOUR<=en_hour)))
  {
// Return 1 if current time is within laboratory hours
    return 1;
	}
  else
// Return 0 if current time is outside laboratory hours
    return 0;
}

	       