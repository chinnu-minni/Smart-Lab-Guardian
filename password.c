#include <string.h> // Header file for string handling functions
#include "types.h" // Header file for user-defined data types
#include "delay.h" // Header file for delay functions
#include "password.h" // Header file for password function declaration

// Header file for LCD interfacing
#include "lcd.h"
// Header file for keypad interfacing
#include "kpm.h"

#include "lcd_new.h"
void Password(u8 *pass) // Function to receive password and store it in the given array
{
	u8 key,i=0; // key stores the pressed key and i represents the password index
	while(1)  // Repeats until the Enter key is pressed
	{
	 	key=KeyScan();  // Reads the key pressed on the keypad
		while(ColScan()==0);		// Waits until the pressed key is released
		if((key>='0') && (key<='9'))// Checks whether the pressed key is a digit
		{
			pass[i]=key; // Stores the entered digit in the password array
			CmdLCD(0xc0+i); // Moves the LCD cursor to the second line at the current position
            CharLCD(key);   // Displays the entered digit temporarily
            delay_ms(100);  // Provides a delay of 100 milliseconds

            CmdLCD(0xc0+i); // Returns the cursor to the same position
            CharLCD('*');   // Replaces the entered digit with an asterisk for password security

            i++;            // Increments the index for the next password digit
        }
        else if(key=='*')   // Checks whether the backspace key is pressed
        {
            CmdLCD(0x10);   // Shifts the LCD display to the left
            CharLCD(' ');   // Displays a blank space
            CmdLCD(0x10);   // Shifts the LCD display to the left again
            i--;            // Decrements the index to remove the previous password digit
        }
        else if(key=='#')   // Checks whether the Enter key is pressed
        {
            pass[i]='\0';   // Adds the null character to terminate the password string
            break;          // Exits the password entry loop
        }
    }
}
