#include "types.h"
// Function declaration to initialize the 4x4 keypad
void InitKPM(void);
// Function declaration to scan keypad columns
u8   ColScan(void);
// Function declaration to check keypad rows
u8   RowCheck(void);
// Function declaration to check keypad columns
u8   ColCheck(void);
// Function declaration to identify the pressed keypad key
u8   KeyScan(void);
// Function declaration to read a multi-digit number from keypad
u32  ReadNum(void);
// Function declaration to read a number with backspace and enter options
void ReadNum2(u32 *,u8 *);

