#include<LPC21XX.H>       // Header file for accessing LPC21XX registers
#include "types.h"        // Header file for user-defined data types
#include "delay.h"        // Header file for delay functions

#define LCD_RS 8          // P0.8 pin is connected to LCD RS pin
#define LCD_RW 10         // P0.10 pin is connected to LCD RW pin
#define LCD_EN 9          // P0.9 pin is connected to LCD Enable pin
#define LCD_DATA 16       // Starting pin for LCD data lines (P0.16)
#define LCD_MODE 4        // Selects 4-bit LCD operating mode

#define CLEAR_LCD 0X01          // Clears the LCD display
#define RET_CUR_HOME 0X02       // Returns cursor to home position
#define SHIFT_CUR_RIGHT 0X06    // Moves cursor to the right
#define SHIFT_CUR_LEFT 0X07     // Moves cursor to the left
#define DSP_OFF 0X08            // Turns OFF the LCD display
#define DSP_ON_CUR_OFF 0X0c     // Turns ON display and turns OFF cursor
#define DSP_ON_CUR_ON 0X0E      // Turns ON display and cursor
#define DSP_ON_CUR_BLK 0X0F     // Turns ON display with blinking cursor
#define SHIFT_DSP_LEFT 0X10     // Shifts the entire display to the left
#define SHIFT_DSP_RIGHT 0X14    // Shifts the entire display to the right

#define MODE_8BIT_1LINE 0X30   // Selects 8-bit mode with 1-line display
#define MODE_4BIT_1LINE 0X20   // Selects 4-bit mode with 1-line display
#define MODE_8BIT_2LINE 0X38   // Selects 8-bit mode with 2-line display
#define MODE_4BIT_2LINE 0X28   // Selects 4-bit mode with 2-line display

#define GOTO_LINE1_POS0 0X80   // Moves cursor to the beginning of line 1
#define GOTO_LINE2_POS0 0XC0   // Moves cursor to the beginning of line 2
#define GOTO_LINE3_POS0 0X94   // Moves cursor to the beginning of line 3
#define GOTO_LINE4_POS0 0XD4   // Moves cursor to the beginning of line 4

#define GOTO_CGRAM_START 0X40  // Sets the LCD address to the beginning of CGRAM