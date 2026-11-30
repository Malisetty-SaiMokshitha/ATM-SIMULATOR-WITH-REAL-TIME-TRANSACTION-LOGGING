#include <lpc21xx.h>	
//include LCD header files
#include <LPC21xx.h>
#include "lcd.h"
#include "delay.h"
#include "interrupt.h"
#include "types.h"
#include "lcd_defines.h"
#include "kpm.h"
// System clock and peripheral clock Macros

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
u32 rtc_data[6];
extern volatile u32 interrupt_flag;
extern u32 valid_date(void);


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


void RTC_Init(void);

void GetRTCTimeInfo(u32 *,u32 *,u32 *);

void DisplayRTCTime(u32,u32,u32);

void GetRTCDateInfo(s32 *,s32 *,s32 *);

void rtc_display(void);

void SetRTCTimeInfo(u32,u32,u32);

void SetRTCDateInfo(u32,u32,u32);

void GetRTCDay(s32 *);

void DisplayRTCDay(u32);

void SetRTCDay(u32);


s32 hour,min,sec,date,month,year,day;


// Array to hold names of days of the week

char week[][4] = {"SUN","MON","TUE","WED","THU","FRI","SAT"};


#define _LPC2148
/*

Initialize the Real-Time Clock (RTC)

This function disables the RTC, sets the prescaler values, 

and then enables the RTC.

*/

void RTC_Init(void) 

{

  // Disable and reset the RTC

	CCR = RTC_RESET;

	

	#ifndef _LPC2148

  

  // Set prescaler integer and fractional parts

	PREINT = PREINT_VAL;

	PREFRAC = PREFRAC_VAL;

  

  // Enable the RTC

	CCR = RTC_ENABLE; 


	#else

  // Enable the RTC with external clock source

	CCR = RTC_ENABLE | RTC_CLKSRC;	

	#endif

}
/*

Get the current RTC time

hour Pointer to store the current hour

minute Pointer to store the current minute

second Pointer to store the current second

*/

void GetRTCTimeInfo(u32 *hour,u32 *minute,u32 *second)
{

	*hour = HOUR;

	*minute = MIN;

	*second = SEC;

}


/*

Display the RTC time on LCD

hour value (0-23)

minute value (0-59)

second value (0-59) seperated by ':'

*/

void DisplayRTCTime(u32 hour, u32 minute, u32 second)

{

	CmdLCD(GOTO_LINE1_POS0);

	CharLCD(hour/10+48);

	CharLCD(hour%10+48);

	CharLCD(':');

	CharLCD(minute/10+48);

	CharLCD(minute%10+48);

	CharLCD(':');

	CharLCD(second/10+48);		

	CharLCD(second%10+48);
	return;	

}


/*

Get the current RTC date

day Pointer to store the current date (1-31)

month Pointer to store the current month (1-12)

year Pointer to store the current year (four digits)

*/

void GetRTCDateInfo(s32 *date, s32 *month, s32 *year)

{

	*date = DOM;

	*month = MONTH;

	*year = YEAR;

}
 void rtc_display(void)

{

	CmdLCD(GOTO_LINE2_POS0);

	CharLCD(DOM/10+48);

	CharLCD(DOM%10+48);

	CharLCD('/');

	CharLCD(MONTH/10+48);

	CharLCD(MONTH%10+48);

	CharLCD('/');

	U32LCD(YEAR);

}


/*

Set the RTC time

Hour to set (0-23)

Minute to set (0-59)

Second to set (0-59)

*/

void SetRTCTimeInfo(u32 hour, u32 minute, u32 second)

{

	HOUR = hour;

	MIN = minute;

	SEC = second;

}


/*

Set the RTC date

day of month to set (1-31)

month to set (1-12)

year to set (four digits)

*/

void SetRTCDateInfo(u32 date, u32 month, u32 year)

{

	DOM = date;

	MONTH = month;

	YEAR = year;

}


/*

Get the current day of the week

dow Pointer to store Day of Week (0=Sunday, ..., 6=Saturday)

*/

void GetRTCDay(s32 *dow)

{

	*dow = DOW; 

}


/*

Display the current day of the week on LCD

dow (Day of Week) (0=Sunday, ..., 6=Saturday)

*/

void DisplayRTCDay(u32 dow)

{

	CmdLCD(GOTO_LINE1_POS0+10);

	StrLCD(week[dow]);

  

}


/*

Set the day of the week in RTC

Day of Week to set (0=Sunday, ..., 6=Saturday)

*/

void SetRTCDay(u32 dow)

{

	DOW = dow;

}
void rtc_edit(void)
{
	unsigned int choice;
	unsigned int value;
	unsigned int digits;
	unsigned int min_value;
	unsigned int max_value;
	unsigned int i;
	unsigned int page;
	unsigned int days;
	unsigned int month;
	unsigned int year;
	unsigned int leap;
	unsigned int cancelled;
	char key;
	page=0;
	while(1)
	{
		//display RTC menu
	   interrupt_flag =0;
		CmdLCD(0x01);
		if(page == 0)
		{
			StrLCD("1.Date 2.Month");
			CmdLCD(0xc0);
			StrLCD("3.Year 4.Day 0>N");
		}
		else
		{
			StrLCD("5.Hour 6.Minute");
			CmdLCD(0xc0);
			StrLCD("7.Sec 8.Exit 0<");
		}
		key=KeyScan();
		if(key == '0')
		{
			page =!page;
			continue;
		}
		if(key <'1' || key >'8')
		{
			CmdLCD(0x01);
			StrLCD("Invaliddata");
			continue;
		}
		choice=key-'0';
		if(choice == 8)
		{
			CmdLCD(0x01);
			StrLCD("Exit RTC Edit");
			return;
		}
		//get current rtc values
		month =MONTH;
		year=YEAR;
		//Calculate leap year
		leap=((year %400 ==0) ||((year % 4 == 0)&&(year %100 !=0)));
		//calculate days in current month
		if(month == 2)
		{
			days = leap ? 29:28;
		}
		else if(month == 4 || month == 6 || month ==9 || month ==11)
		{
			days=30;
		}
		else
		{
			days=31;
		}
		//select rtc field
		switch(choice)
		{
			case 1:CmdLCD(0x01);
			StrLCD("enter date:");
			min_value=1;
			max_value = days;
			digits=2;
			break;
			case 2:CmdLCD(0x01);
			StrLCD("Enter month:");
			min_value=1;
			max_value = 12;
			digits=2;
			break;
			case 3:CmdLCD(0x01);
			StrLCD("Enter year:");
			min_value=0;
			max_value=99;
			digits=2;
			break;
			case 4:CmdLCD(0x01);
			StrLCD("Enter day 0-6:");
			min_value=0;
			max_value=6;
			digits=1;
			break;
			case 5:CmdLCD(0x01);
			StrLCD("Enter hour:");
			min_value=0;
			max_value=23;
			digits=2;
			break;
			case 6:CmdLCD(0x01);
			StrLCD("Enter minute:");
			min_value=0;
			max_value=59;
			digits=2;
			break;
			case 7:CmdLCD(0x01);
			StrLCD("Enter second:");
			min_value=0;
			max_value=59;
			digits=2;
			break;
		}
		//read keypad input
		value =0;
		i=0;
		cancelled =0;
		CmdLCD(0xc0);
		while(i<digits)
		{
			key =KeyScan();
			if(key >= '0' && key <= '9')
			{
				value =(value * 10)+(key-'0');
				CharLCD(key);
				delay_s(1);
				i++;
			}
			else if(key == '*')
			{
				if(i>0)
				{
					i--;
					value=value/10;
					CmdLCD(0x10);
					CharLCD(' ');
					CmdLCD(0x10);
				}
			}
			else if(key =='#')
			{
				cancelled = 1;
				break;
			}
			}
			if(cancelled)
			{
				continue;
			}
			//validate entered value
			if((i!= digits )|| (value < min_value )||(value > max_value))
			{
				CmdLCD(0x01);
				StrLCD("Invalid value");
				delay_s(1);
				continue;
			}
			//Additional date validation
			if(choice == 2)
			{
				month = value;
				if(month == 2)
				{
					days=(leap) ? 29:28;
				}
				else if(month == 4 || month ==6 ||month ==9 ||month ==11)
				{
					days =30;
				}
				else
				{
					days=31;
				}
				if(DOM >days)
				{
					CmdLCD(0x01);
					StrLCD("Invalid month");
					continue;
				}
			}
			if(choice == 3)
			{
				year = 2000+value;
				leap = (((year % 400)==0)||((year % 4 ==0)&&(year %100 != 0)));
				 if(month == 2)
				{
					days=(leap) ? 29:28;
				}
				else if(month == 4 || month ==6 ||month ==9 ||month ==11)
				{
					days =30;
				}
				else
				{
					days=31;
				}
				if(DOM >days)
				{
					CmdLCD(0x01);
					StrLCD("Invalid year");
					continue;
				}
			}
			//Stop rtc without resetting counters
			CCR &= ~0x01U;
			//Update only selected rtc field 
			switch(choice)
			{
				case 1:DOM=value;
				break;
				case 2:MONTH=value;
				break;
				case 3:YEAR=2000+value;
				break;
				case 4:DOW=value;
				break;
				case 5:HOUR=value;
				break;
				case 6:MIN=value;
				break;
				case 7:SEC=value;
				break;
			}
			//RESTART RTC
			CCR |=0X02;
			//REFRESH RTC DATA
			GetRTCTimeInfo(&rtc_data[3],&rtc_data[4],&rtc_data[5]);
			CmdLCD(0x01);
			StrLCD("rtc UPDATED");
			//RETURN TO MENU AFTER UPDATING
		}
}
void display_time(void)
{
	u32 hour,minute,second;
	GetRTCTimeInfo(&hour,&minute,&second);
	CmdLCD(0x80);
	DisplayRTCTime(hour,minute,second);
	return;
	
}
void display_datetime(void)
{
	CmdLCD(0x01);
	display_time();
	CmdLCD(0xc0);
	rtc_display();
	delay_ms(300);
	CmdLCD(0x01);
	return;
}
