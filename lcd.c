#include "types.h"
#include <LPC21XX.H>
#include "defines.h"
#include "lcd_new.h"
#include "delay.h"
// Function to send data or commands to LCD
void WriteLCD(u8 dat){
// Send 8-bit data to LCD data pins
	WRITEBYTE(IOPIN0,LCD_DATA,dat);
 // Select write operation
	IOCLR0=1<<LCD_RW;
// Enable LCD to accept data
	IOSET0=1<<LCD_EN;
	delay_us(1);
// Disable LCD enable signal
	IOCLR0=1<<LCD_EN;
// Wait for LCD to complete the operation
	delay_ms(2);
}
// Function to send a command to LCD
void CmdLCD(u8 Cmd){
// Select command register (RS=0)
	IOCLR0=1<<LCD_RS;
// Send command to LCD
	WriteLCD(Cmd);
}
// Function to display a single character on LCD
void CharLCD(u8 asciival){
 // Select data register (RS=1)
	IOSET0=1<<LCD_RS;
// Send ASCII character to LCD
	WriteLCD(asciival);
}
// Function to initialize LCD
void InitLCD(void){
 // Configure LCD data pins as output
	IODIR0|=((u32)0XFF<<LCD_DATA);
 // Configure RS, RW and EN pins as output
	IODIR0|=(1<<LCD_RS)|(1<<LCD_RW)|(1<<LCD_EN);
// Wait for LCD power-on initialization
	delay_ms(15);
   // Send LCD initialization command
	CmdLCD(0X30);
	delay_ms(4);
	delay_us(100);
// Send initialization command again
	CmdLCD(0X30);
// Configure LCD for 8-bit mode and 2 lines
	CmdLCD(MODE_8BIT_2LINE);
// Turn ON display, cursor and blinking cursor
	CmdLCD(DSP_ON_CUR_BLK);
// Clear LCD display
	CmdLCD(CLEAR_LCD);
// Shift cursor to the right after entering a character
	CmdLCD(SHIFT_CUR_RIGHT);
}
// Function to display a string on LCD
void StrLCD(s8 *s){
 // Display characters until null character is encountered
	while(*s)
	CharLCD(*s++);
}
// Function to display an unsigned 32-bit integer on LCD
void u32LCD(u32 n){
 // Array to store individual digits
	u8 a[10];
	s32 i=0;
// Check whether the number is zero
	if(n==0){
		CharLCD('0');
	}
	else {
 // Extract digits and store them in reverse order
		while(n>0){
			a[i]=(n%10)+48;
			n/=10;
			i++;
		}
 // Display digits in correct order
		for(--i;i>=0;i--){
			CharLCD(a[i]);
		}
	}
}
// Function to display a signed 32-bit integer on LCD
void s32LCD(s32 sn){
// Check whether the number is negative
	if(sn<0){
// Display negative sign
		CharLCD('-');
// Convert negative number into positive
		sn=-sn;
	}
// Display the integer value
	u32LCD(sn);
}
// Function to display a floating-point number on LCD
void f32LCD(f32 fn,u8 ndp){
	u32 n,i;
// Check whether the number is negative
	if(fn<0.0){
 // Display negative sign
		CharLCD('-');
// Convert negative value into positive
		fn=-fn;
	}
	n=fn;
	u32LCD(n);
	CharLCD('.');
// Extract and display digits after decimal point
	for(i=0;i<ndp;i++){
		fn=(fn-n)*10;
 // Extract and display integer part
		n=fn;
		CharLCD(n+48);
	}
}
// Function to create custom characters in LCD CGRAM
void BuildCGRAM(u8 *p,u8 nBytes){
	u32 i;
// Select starting address of CGRAM
	CmdLCD(GOTO_CGRAM_START);
// Select LCD data register
	IOSET0=1<<LCD_RS;
// Select write operation
	IOCLR0=1<<LCD_RW;
// Write custom character pattern bytes into CGRAM
	for(i=0;i<nBytes;i++){
		WriteLCD(p[i]);
	}
	CmdLCD(GOTO_LINE1_POS0);
}
