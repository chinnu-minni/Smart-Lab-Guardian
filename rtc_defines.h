// Calculates the integer part of the RTC prescaler value
#define PREINT_VAL  ((int) ((PCLK / 32768) - 1))
// Calculates the fractional part of the RTC prescaler value
#define PREFRAC_VAL (PCLK -((PREINT_VAL + 1) * 32768))
// Defines bit 0 to enable the RTC
#define RTC_ENABLE (1<<0)
// Defines bit 1 to reset the RTC
#define RTC_RESET (1<<1)
// Defines bit 4 to select the RTC clock source
#define RTC_CLKSRC  (1<<4) 
