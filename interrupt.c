#include <LPC21xx.h>
#include "lcd.h"
#include "kpm.h"
#include "types.h"
#include "delay.h"
#include "interrupt.h"
volatile u32 interrupt_flag=0;
 extern u32 rtc_data[6];
//einto initialisation

void eint0_init(void)
{
	//p0.3 as eint0
	PINSEL0&=~(3<<6);
	PINSEL0|=(3<<6);
	//edge triggered

	//configure irq
	VICIntSelect &= ~(1<<15);
	VICVectAddr0=(u32)eint0_isr;
	VICVectCntl0=(1<<5)|15;
	EXTINT=1<<0;
	VICIntEnable |= 1<<15;

	EXTMODE |=(1<<1);
	//falling edge
	EXTPOLAR&=~(1<<1);
}
//eint0 isr
void eint0_isr(void)__irq
{
	interrupt_flag=1;
	EXTINT=1<<1;
	VICVectAddr=0;
}
//VIC initialisation
void rtc_init(void)
{
	CCR =0x02;
	SEC =0;
	MIN=0;
	HOUR=10;
	DOM=7;
	MONTH=11;
	YEAR=2026;
	CCR=0x01;
}
//rtc display	 
//leap year check

static u32 leap_year(u32 year)
{
	if(((year%400)==0)||(((year%4)==0)&&(year%100!=0)))
	return 1;
	return 0;
}

//validate rtc values
u32 valid_date(void)
{
	u32 day;
	u32 year;
	year=2000+rtc_data[5];
	if(rtc_data[0]>23 || rtc_data[1]>59 ||
	rtc_data[2]>59 || rtc_data[3]<1 ||rtc_data[4]<1 ||
	rtc_data[4]>12 ||rtc_data[5]>99)
	return 0;
	if(rtc_data[4]==2)
		day=28+leap_year(year);
		else if(rtc_data[4]==4 ||rtc_data[4]==6||
				rtc_data[4]==9||rtc_data[4]==11)
				day=30;
		else
			day=31;
	if(rtc_data[3]>day)
		return 0;
		return 1;
	}
							 
