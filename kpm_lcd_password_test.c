//kpm_lcd_pwd_test.c
#include "kpm.h"
#include <LPC21xx.h>
#include "defines.h"
#include "lcd_new.h"
#include "lcd.h"
#include "password.h"
#include <string.h>
// Function declaration for password verification
int check_pwd(void);
// Array to store the entered 4-digit password
u8 pwd[5];
int check_pwd()
{
 // Display password entry message
	//InitKPM();
	//InitLCD();
	StrLCD("->PWD 4Digits");
	while(1)
	{
// Move LCD cursor to the second line
		//pwd=0;
		CmdLCD(GOTO_LINE2_POS0);
// Read password from keypad
		Password(pwd);
		//ReadNum2(&pwd,&lastKey);
 // Compare entered password with the correct password
		if((strcmp((const u8 *)pwd,"1234"))==0)
		{
 // Clear LCD and display password matched message
			CmdLCD(CLEAR_LCD);
			StrLCD("PWD MATCH");
// Return 1 for successful password verification
			return 1;
		}
		else
		{
// Clear LCD and display password failed message
			CmdLCD(CLEAR_LCD);
			StrLCD("PWD FAIL");
  // Return 0 for incorrect password
			return 0;
		}
  }
}



