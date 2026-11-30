#include <lpc21xx.h>
#include "types.h"
#include "lcd_defines.h"
#include "defines.h"
#include "lcd.h"
#include "rtc.h"
#define FOSC 12000000

#define CCLK (5*FOSC)    

#define PCLK (CCLK/4)


// RTC Prescaler Calculation Macros

// RTC requires 32.768 kHz clock for 1-second increment.

// PREINT and PREFRAC registers divide PCLK to generate 32.768 kHz.


// PREINT = int (PCLK / 32768) - 1;

// PREFRAC = PCLK -((PREINT + 1) * 32768);

// Note: This information collected from LPC2129 Manual


#define PREINT_VAL (int) ((PCLK / 32768) - 1)

#define PREFRAC_VAL (PCLK -((PREINT_VAL + 1) * 32768))
//RTC Control Register (CCR) Bit Definitions

// Bit 0 ? Clock Enable --> 1 = Enable RTC counters  0 = Disable RTC counters

#define RTC_ENABLE (1<<0)


// Bit 1 ? Clock Reset --> 1 = Reset RTC counters    0 = Normal operation

#define RTC_RESET (1<<1)

 


//only for LPC2148

// Bit 4 ? Clock Source Select 

// 1 = Use external 32.768 kHz oscillator

// 0 = Use internal PCLK as RTC clock source

#define RTC_CLKSRC (1<<4)




#define SUN 0

#define MON 1

#define TUE 2

#define WED 3

#define THU 4

#define FRI 5

#define SAT 6


void RTC_Init(void)
{
	//disable and reset the RTC
	//CCR=RTC_RESET;
	#ifdef CPU_LPC2148
	CCR=RTC_ENABLE|RTC_CLKSRC;
	#else
	PREINT=PREINT_VAL;
	PREFRAC=PREFRAC_VAL;
	CCR=RTC_ENABLE;
	#endif
}
	void SET_RTC_Time_Info(u32 hour,u32 minute,u32 second)
	{
		HOUR=hour;
		MIN=minute;
		SEC=second;
	}
    void GET_RTC_Time_Info(u32 *hour,u32 *minute,u32 *second)
	{
		*hour=HOUR;
		*minute=MIN;
		*second=SEC;
	}
	void Display_RTC_Time(u32 hour,u32 minute,u32 second)
	{
		CmdLCD(GOTO_LINE1_POS0);
		WriteLCD(hour/10+48);
		WriteLCD(hour%10+48);
		WriteLCD(':');
		WriteLCD(minute/10+48);
		WriteLCD(minute%10+48);
		WriteLCD(':');
		WriteLCD(second/10+48);
		WriteLCD(second%10+48);
	}
	void SET_RTC_Date_Info(u32 date,u32 month,u32 year)
	{
		DOM=date;
		MONTH=month;
		YEAR=year;
	}
	void GET_RTC_Date_Info(s32 *date,s32 *month,s32 *year)
	{
		*date=DOM;
		*month=MONTH;
		*year=YEAR;
	}
	void Display_RTC_Date(u32 date,u32 month,u32 year)
	{
		CmdLCD(GOTO_LINE2_POS0);
		WriteLCD(date/10+48);
		WriteLCD(date%10+48);
		WriteLCD('/');
		WriteLCD(month/10+48);
		WriteLCD(month%10+48);
		WriteLCD('/');
	}
