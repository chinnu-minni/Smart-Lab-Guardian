#include "types.h"          // Includes user-defined data types

void WriteLCD(u8 dat);      // Sends 8-bit data/command to the LCD
void CmdLCD(u8 Cmd);         // Sends a command instruction to the LCD
void CharLCD(u8 asciival);   // Displays a single ASCII character on the LCD
void InitLCD(void);          // Initializes the LCD
void StrLCD(s8 *);           // Displays a string on the LCD
void u32LCD(u32);            // Displays an unsigned integer on the LCD
void s32LCD(s32);            // Displays a signed integer on the LCD
void f32LCD(f32 num,u8 n);   // Displays a floating-point number with n decimal places
void BuildCGRAM(u8 *,u8);    // Creates a custom character in LCD CGRAM