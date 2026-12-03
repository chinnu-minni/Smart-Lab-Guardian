#include <LPC21XX.H>
#include "types.h"
#include "lcd.h"
#include "kpm_defines.h"
#include "kpm.h"
#include "delay.h"
#include "defines.h"
#include "lcd_new.h"
#include "delay.h"
#include "edit_rtc.h"
//interrupt 0 defines-RTC Edit
#define EINT0_PIN_0_1 0//P0.1
#define EINT0_PIN_FUNC 0x0000000C
#define EINT0_VIC_CHNO 14
//interrupt 1 defines-Buzzer
#define EINT1_PIN_0_3 0//P0.1
#define EINT1_PIN_FUNC 0x000000C0
#define EINT1_VIC_CHNO 15
// Buzzer and LED pin definitions
#define BUZZ 25//P1.24
#define D1_LED 5
#define D2_LED 6

// Function declaration for displaying the main menu
void menu(void);
// Global interrupt flags to indicate interrupt occurrence
volatile u32 extint0_flag;
volatile u32 extint1_flag;
// Accessing laboratory start and end time variables
extern u32 st_hour,st_min,en_hour,en_min;
// Interrupt Service Routine declarations
void eint0_isr(void) __irq;
void eint1_isr(void) __irq;

void eint0_enable(void)
{
  //cfg p0.1 pin as EINT0 pin
  PINSEL0&= ~(3<<(1*2));//2,3
  PINSEL0 |= EINT0_PIN_FUNC;
  
  //EINT0 Configuration
  VICVectCntl0=(1<<5)|EINT0_VIC_CHNO;
  VICVectAddr0=(unsigned)eint0_isr;

   //EINT1 Configuration
  //VICVectCntl1=(1<<5)|EINT1_VIC_CHNO;
  //VICVectAddr1=(unsigned)eint1_isr;
// Clear pending EINT0 interrupt flag
 EXTINT=(1<<0);
// Configure EINT0 as edge-sensitive interrupt
  EXTMODE=(1<<0);
  //enable eint0 into VIC
// Enable EINT0 interrupt in VIC
  VICIntEnable=1<<EINT0_VIC_CHNO; 
    //EXTINT=(1<<0);
  //EXTMODE=(1<<0);
//  EXTPOLAR &= ~((1<<0) | (1<<1));
 
}
void eint1_enable(void)
{
  //cfg p0.1 pin as EINT0 pin
  PINSEL0&= ~(3<<6);//2,3
  PINSEL0 |= EINT1_PIN_FUNC;
  
  //EINT0 Configuration
  VICVectCntl1=(1<<5)|EINT1_VIC_CHNO;
  VICVectAddr1=(unsigned)eint1_isr;

   //EINT1 Configuration
  //VICVectCntl1=(1<<5)|EINT1_VIC_CHNO;
  //VICVectAddr1=(unsigned)eint1_isr;
 EXTINT=(1<<1);
  EXTMODE=(1<<1);
  //enable eint0 into VIC
  VICIntEnable=1<<EINT1_VIC_CHNO; 
    //EXTINT=(1<<0);
  //EXTMODE=(1<<0);
//  EXTPOLAR &= ~((1<<0) | (1<<1));
 
}
// Interrupt Service Routine for External Interrupt 0
void eint0_isr(void) __irq
{
// Set flag when EINT0 interrupt occurs
  //isr activity start
   //iflag=1;
   	 extint0_flag=1;
	 //menu();
  //isr activity end
 // Clear EINT0 interrupt flag
  EXTINT=1<<0;
// Inform VIC that interrupt service is completed
  VICVectAddr=0;
 }
// Interrupt Service Routine for External Interrupt 1
void eint1_isr(void) __irq
{
  //isr activity start
//  | (3<<(3*2)));
  //on buzzer
  //IOPIN1^= 1<< EINT1_STATUS_BUZZ ;
// Set flag when EINT1 interrupt occurs
  extint1_flag=1;
 	/* CmdLCD(CLEAR_LCD);
	  CmdLCD(GOTO_LINE1_POS0);
	  StrLCD("EMERGENCY");
	  CmdLCD(GOTO_LINE2_POS0);
	  StrLCD("Devices Off");
	  IOCLR0=1<<D1_LED | 1<<D2_LED;
	  //IOSET1=1<<BUZZ;
	  IOPIN0^=1<<BUZZ;
	  delay_s(3);
	  IOSET0=1<<BUZZ;*/
  //isr activity end
 // Clear EINT1 interrupt flag
  	EXTINT=1<<1;
 // Inform VIC that interrupt service is completed
  	VICVectAddr=0;
 }
// Function to display and handle the main menu
void menu(void)
{
// Variable to store user-selected option
  u32 op=0;
c:
// Display menu heading
  CmdLCD(CLEAR_LCD);
  CmdLCD(GOTO_LINE1_POS0);
  StrLCD("Choose option:");
  delay_ms(500);
// Display available menu options
  CmdLCD(CLEAR_LCD);
  CmdLCD(GOTO_LINE1_POS0);
  StrLCD("1.RTC Edit");
  CmdLCD(GOTO_LINE2_POS0);
  StrLCD("2.LabTime Edit");
// Display exit option
  CmdLCD(GOTO_LINE1_POS0 + 10);
  StrLCD("3.Exit");
  //delay_s(2);
 // Read keypad option
  op=KeyScan();
  op=op-48;
  //CmdLCD(CLEAR_LCD);
  //CmdLCD(GOTO_LINE1_POS0);
  //StrLCD("Enter option:");
  //CmdLCD(GOTO_LINE2_POS0);
  
  if(op==1)
  {
// Call function to edit RTC time
   RTC_edit();
 // Return to main menu
   goto  c;
   }
   if(op==2)
   {
// Call function to edit laboratory start and end times
   Lab_time_edit(&st_hour,&st_min,&en_hour,&en_min);
// Return to main menu
   goto c;
   }
   if(op==3)
   {
 // Exit from the main menu
     return;
   }
}


