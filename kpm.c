//kpm.c
#include <LPC21xx.h>
#include "types.h"
#include "defines.h"
#include "kpm_defines.h"
#include "lcd.h"
#include "lcd_new.h"
/*
u8 kpmLUT[4][4]=
{
	{0,1,2,3},
	{4,5,6,7},
	{8,9,10,11},
	{12,13,14,15}
};
*/


u8 kpmLUT[4][4]=
{
	{'7','8','9','A'},
	{'4','5','6','B'},
	{'1','2','3','C'},
	{'*','0','#','D'}
};

void InitKPM(void)
{
  //ground all row lines
  WRITENIBBLE(IODIR1,ROW0,15);	
	//all col lines are input high
	//default any input & high
}	

u8 ColScan(void)
{
	u8 t;
	t=(READNIBBLE(IOPIN1,COL0)<15)?0:1;
	return t; 
}

u8 RowCheck(void)
{
	u8 r;
	for(r=0;r<4;r++)
	{
		//ground iteratively one row
		//at a time,keeping other rows high
		WRITENIBBLE(IOPIN1,ROW0,~(1<<r)&0X0F);
		//check if key was pressed in that row
		if(!ColScan())
			break;
	}
  //re-initialize all rows as ground
  WRITENIBBLE(IOPIN1,ROW0,0);
  return r; 	
}

u8 ColCheck(void)
{
	u8 c;
	for(c=0;c<4;c++)
	{
		if(READBIT(IOPIN1,COL0+c)==0)
			break;
	}
	return c;
}

u8 KeyScan(void)
{
	 u8 r,c,keyV;	 
   //wait for any key press
   while(ColScan());
   //if any key pressed,
   //identify row in which key was pressed
   r=RowCheck();
   //identify col in which key was pressed
   c=ColCheck();
   //extract key value from LUT
   keyV=kpmLUT[r][c];
	delay_ms(100);
   return keyV;	
}
// Function to read a multi-digit number from the keypad
u32 ReadNum(void)
{
// Variable to store the pressed key and entered number
	u32 keyV,sum=0;
	while(1)
	{
 // Scan keypad and read the pressed key
		keyV=KeyScan();
// Check whether the pressed key is a digit (0-9)
		if((keyV>='0') && (keyV<='9'))
		{
// Convert ASCII digit into integer and append it to the number
			sum=(sum*10)+(keyV-'0');
 // Display the entered number on the second LCD line
			CmdLCD(GOTO_LINE2_POS0);
			u32LCD(sum);
 // Wait until the pressed key is released
			while(ColScan()==0);
		}
		else
		{
 // Check whether the clear key is pressed
			if(keyV=='C')
			{
 // Clear the LCD display
				CmdLCD(CLEAR_LCD);
			}
			while(ColScan()==0);
			break;
		}
	}
	return sum;
}

/*void ReadNum2(u32 *num,u8 *lastKey)
{
	u8 i=0,j;
	*num=0;
	while(1)
	{
		*lastKey=KeyScan();
		if((*lastKey>='0') && (*lastKey<='9'))
		{
			if(i<4){
				*num=(*num * 10)+(*lastKey-'0');
				CharLCD('*');
				i++;
			}
		}
		else if(*lastKey=='/'){
		if(i>0){
		*num=*num/10;
		i--;
			CmdLCD(GOTO_LINE2_POS0);
			for(j=0;j<i;j++){
			CharLCD('*');
			}
		}
	}
	else if(*lastKey=='C'){
	*num=0;
	i=0;
	CmdLCD(GOTO_LINE2_POS0);
	for(j=0;j<16;j++){
	CharLCD(' ');
	CmdLCD(GOTO_LINE2_POS0);
	}
	}
	else if(*lastKey=='+'){
	while(ColScan()==0);
	break;
	}
	while(ColScan()==0);
	}
	}	 */

	void ReadNum2(u32 *num,u8 *lastKey)
{
	while(1)
	{
// Scan keypad and store the pressed key
		*lastKey=KeyScan();

        // Provide a small delay for keypad debouncing

		delay_ms(100);
  // Wait until the pressed key is released
				while(ColScan()==0);
 // Check whether the pressed key is a digit (0-9)
		if((*lastKey>='0') && (*lastKey<='9'))
		{
// Convert ASCII digit into integer and append it to the number
			*num=(*num * 10)+(*lastKey-'0');
// Move LCD cursor to the second line
			CmdLCD(GOTO_LINE2_POS0);
// Display the entered number
			u32LCD(*num);
			//while(ColScan()==0);
		}
// Check whether backspace (*) key is pressed
		else if(*lastKey=='*')
			{
// Move LCD cursor one position backward
				CmdLCD(0x10);
// Erase the previous character
				CharLCD(' ');
				CmdLCD(0x10);
// Remove the last digit from the stored number
				*num/=10;
			}
// Check whether enter (#) key is pressed
			else if(*lastKey=='#')
// Exit the number reading loop
			break;
		}
	}





