#include <LPC214X.H> 
#include "types.h" // Header file for user-defined data types
#include "delay.h" // Header file for delay functions
#include "lcd.h" // Header file for LCD interfacing functions
#include "lcd_new.h" // Header file for LCD operations
#include "kpm.h"  // Header file for keypad interfacing functions
#include "kpm_defines.h" // Header file for keypad pin definitions
#include "rtc.h" // Header file for RTC interfacing functions
#include "rtc_defines.h"// Header file for RTC register and pin definitions
#include "tsop.h"  // Header file for IR receiver interfacing
#include "password.h" // Header file for password verification
#include "edit_rtc.h" // Header file for RTC editing functions
#define D1_LED 5           // Defines P0.5 as Device 1 LED pin
#define D2_LED 6           // Defines P0.6 as Device 2 LED pin
#define BUZZ 25            // Defines P0.25 as buzzer pin (Check actual hardware connection)

void Init_extint1(void);   // Function prototype for initializing External Interrupt 1
void Init_extint0(void);   // Function prototype for initializing External Interrupt 0

extern volatile u32 extint0_flag; // Accesses the external interrupt 0 flag defined in another file
extern volatile u32 extint1_flag; // Accesses the external interrupt 1 flag defined in another file

extern u32 st_hour,st_min,en_hour,en_min; // Accesses laboratory starting and ending time variables

s32 hour,min,sec,date,month,year,day; // Variables to store RTC time and date information
enum days{SUN,MON,TUE,WED,THU,FRI,SAT}; // Defines numerical values for the days of the week

u32 rtc_stop;             // Flag used to control RTC display updates

int Lab_access()
{
  if(check_pwd()==1)       // Checks whether the entered password is correct
  {
      if(time_boundary_check()==1) // Checks whether the current time is within laboratory working hours
      {
          return 1;        // Returns 1 if password and time conditions are satisfied
      }
      else
      {
          return 0;        // Returns 0 if the laboratory timing is invalid
      }
  }
  else
  {
      return 0;            // Returns 0 if the entered password is incorrect
  }
}

main()
{
  u32 addr,command,toggle; // Variables to store IR remote address, command and toggle information

  InitLCD();               // Initializes the LCD
  InitKPM();               // Initializes the keypad
  RTC_Init();              // Initializes the Real-Time Clock
  //Init_interrupt();      // Calls the general interrupt initialization function if required

  eint1_enable();          // Enables External Interrupt 1
  eint0_enable();          // Enables External Interrupt 0
  init_RC5();              // Initializes the RC5 infrared communication protocol

  //SetRTCTimeInfo(10,0,0); // Sets the RTC time to 10:00:00
  SetRTCDateInfo(24,11,2026); // Sets the RTC date to 24-11-2026
  SetRTCDay(MON);          // Sets the day of the week to Monday

  IODIR0|=1<<D1_LED | 1<<D2_LED; // Configures Device 1 and Device 2 LED pins as output pins
  IOSET0=1<<D1_LED | 1<<D2_LED;  // Turns OFF both active-low LEDs

  IODIR0|=1<<BUZZ;         // Configures the buzzer pin as an output pin
  //IOCLR0=1<<BUZZ;        // Optional: Sets the buzzer pin LOW

  while(1)                 // Repeats until laboratory access is approved
  {
    if(Lab_access()==1)    // Checks password and laboratory working time
    {
      delay_ms(100);       // Provides a delay of 100 milliseconds
      CmdLCD(CLEAR_LCD);   // Clears the LCD
      CmdLCD(GOTO_LINE1_POS0); // Moves cursor to the beginning of the first line
      StrLCD("Access Approved"); // Displays access approval message
      break;               // Exits the access checking loop
    }
    else
    {
      delay_ms(500);       // Provides a delay of 500 milliseconds
      CmdLCD(CLEAR_LCD);   // Clears the LCD
      CmdLCD(GOTO_LINE1_POS0); // Moves cursor to the beginning of the first line
      StrLCD("No Access"); // Displays access denied message
      delay_ms(500);       // Waits for 500 milliseconds before checking again
    }
  }

  delay_s(1);              // Waits for one second

  CmdLCD(CLEAR_LCD);       // Clears the LCD
  CmdLCD(GOTO_LINE1_POS0); // Moves cursor to the first line
  StrLCD("Welcome to Lab"); // Displays laboratory welcome message
  delay_s(1);              // Waits for one second

  CmdLCD(CLEAR_LCD);       // Clears the LCD

  GetRTCTimeInfo(&hour,&min,&sec); // Reads current time from RTC
  GetRTCDateInfo(&date,&month,&year); // Reads current date from RTC
  GetRTCDay(&day);         // Reads current day from RTC

w: rtc_stop=0;             // Resets the RTC display control flag

  while(1)                 // Main infinite loop for laboratory control
  {
    if(extint1_flag==1)    // Checks whether External Interrupt 1 has occurred
    {
      extint1_flag=0;      // Clears the External Interrupt 1 flag

      CmdLCD(CLEAR_LCD);   // Clears the LCD
      CmdLCD(GOTO_LINE1_POS0); // Moves cursor to the first line
      StrLCD("EMERGENCY"); // Displays emergency message
      CmdLCD(GOTO_LINE2_POS0); // Moves cursor to the second line
      StrLCD("Devices Off"); // Displays devices OFF message

      IOSET0=1<<D1_LED | 1<<D2_LED; // Turns OFF both active-low LEDs

      //IOSET1=1<<BUZZ;    // Optional: Sets buzzer pin HIGH using Port 1 register
      IOSET0=1<<BUZZ;     // Sets buzzer pin HIGH to activate the buzzer if active-high

      delay_s(3);          // Keeps the buzzer ON for three seconds

      IOCLR0=1<<BUZZ;      // Sets buzzer pin LOW to turn OFF the buzzer

      //IOPIN0^=1<<BUZZ;   // Optional: Toggles the buzzer pin state
      //delay_s(3);        // Optional: Provides a three-second delay
      //extint1_flag=0;    // Optional: Clears the interrupt flag again

      CmdLCD(CLEAR_LCD);   // Clears the LCD
      goto w;              // Returns to the beginning of the main control section
    }

    if(extint0_flag==1)    // Checks whether External Interrupt 0 has occurred
    {
      extint0_flag=0;      // Clears the External Interrupt 0 flag
      menu();              // Calls the menu function to edit RTC settings
      CmdLCD(CLEAR_LCD);   // Clears the LCD
      goto w;              // Returns to the beginning of the main control section
    }

    if(time_boundary_check()==1) // Checks whether the current time is within laboratory working hours
    {
      /*CmdLCD(CLEAR_LCD); // Optional: Clears the LCD
      CharLCD('A');        // Optional: Displays character A
      delay_s(2);          // Optional: Waits for two seconds*/

      while((extint0_flag!=1) && (extint1_flag!=1)) // Runs until an external interrupt occurs
      {
        if (rtc_stop==0)   // Checks whether RTC display updates are enabled
        {
          DisplayRTCTime(HOUR,MIN,SEC); // Displays current RTC time
          DisplayRTCDate(DOM,MONTH,YEAR); // Displays current RTC date
        }

        if(readrc5(&addr,&command,&toggle)) // Checks whether a valid RC5 IR signal is received
        {
          rtc_stop=1;      // Stops continuous RTC display updates after receiving an IR command

          switch(command)  // Selects the operation based on the received IR command
          {
            case 1:
              IOCLR0=(1<<D1_LED); // Turns ON Device 1 LED (active-low)
              CmdLCD(CLEAR_LCD);  // Clears the LCD
              CmdLCD(GOTO_LINE1_POS0); // Moves cursor to the first line
              StrLCD("Device 1 - ON"); // Displays Device 1 ON status
              //d1=1;            // Optional: Updates Device 1 status variable
              break;             // Exits the switch statement

            case 2:
              IOSET0=(1<<D1_LED); // Turns OFF Device 1 LED (active-low)
              CmdLCD(CLEAR_LCD);  // Clears the LCD
              CmdLCD(GOTO_LINE1_POS0); // Moves cursor to the first line
              StrLCD("Device 1 - OFF"); // Displays Device 1 OFF status
              //d1=0;            // Optional: Updates Device 1 status variable
              break;             // Exits the switch statement

            case 3:
              IOCLR0=(1<<D2_LED); // Turns ON Device 2 LED (active-low)
              CmdLCD(CLEAR_LCD);  // Clears the LCD
              CmdLCD(GOTO_LINE1_POS0); // Moves cursor to the first line
              StrLCD("Device 2 - ON"); // Displays Device 2 ON status
              //d2=1;            // Optional: Updates Device 2 status variable
              break;             // Exits the switch statement

            case 4:
              IOSET0=(1<<D2_LED); // Turns OFF Device 2 LED (active-low)
              CmdLCD(CLEAR_LCD);  // Clears the LCD
              CmdLCD(GOTO_LINE1_POS0); // Moves cursor to the first line
              StrLCD("Device 2 - OFF"); // Displays Device 2 OFF status
              //d2=0;            // Optional: Updates Device 2 status variable
              break;             // Exits the switch statement
          }

          /*CmdLCD(CLEAR_LCD); // Optional: Clears the LCD
          CmdLCD(GOTO_LINE1_POS0); // Moves cursor to the first line
          if(d1==1)          // Checks whether Device 1 is ON
          StrLCD("Device 1 - ON"); // Displays Device 1 ON status
          else
          StrLCD("Device 1 - OFF"); // Displays Device 1 OFF status

          if(d2==1)          // Checks whether Device 2 is ON
          StrLCD("Device 2 - ON"); // Displays Device 2 ON status
          else
          StrLCD("Device 2 - OFF"); // Displays Device 2 OFF status
          } */
        }
      }
    }
    else                  // Executes when the current time is outside laboratory working hours
    {
      IOSET0=(1<<D1_LED) | (1<<D2_LED); // Turns OFF both active-low LEDs

      //d1=0;               // Optional: Updates Device 1 status variable
      //d2=0;               // Optional: Updates Device 2 status variable

      CmdLCD(CLEAR_LCD);   // Clears the LCD
      CmdLCD(GOTO_LINE1_POS0); // Moves cursor to the first line
      StrLCD("TIMED OUT");  // Displays laboratory timing expired message
      CmdLCD(GOTO_LINE2_POS0); // Moves cursor to the second line
      StrLCD("LAB IS CLOSED"); // Displays laboratory closed message

      while(time_boundary_check()==0); // Waits until laboratory working hours begin again
    }
  }
}