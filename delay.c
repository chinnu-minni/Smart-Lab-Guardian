//delay.c
#include"types.h"
// Generates delay in microseconds
void delay_us(u32 dlyUS)
{
 // Multiplies the required delay by 12 to generate approximately 1 microsecond delay per count
	for(dlyUS*=12;dlyUS>0;dlyUS--);
}
// Generates delay in milliseconds
void delay_ms(u32 dlyMS){
// Multiplies the required delay by 12000 to generate approximately 1 millisecond delay per count
 	for(dlyMS*=12000;dlyMS>0;dlyMS--);
 }
// Generates delay in seconds

void delay_s(u32 dlyS)
{
// Multiplies the required delay by 12000000 to generate approximately 1 second delay per count
	for(dlyS*=12000000;dlyS>0;dlyS--);
}

