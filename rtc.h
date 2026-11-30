#ifndef __RTC_H
#define __RTC_H
#include "types.h"
void RTC_Init(void);
void SetRTCTimeInfo(u32 hour,u32 minute,u32 second);
void GetRTCTimeInfo(u32 *hour,u32 *minute,u32 *second);
void DisplayRTCTime(u32 hour,u32 minute,u32 second);
void SetRTCDateInfo(u32 date,u32 month,u32 year);
void GetRTCDateInfo(u32 *date,u32 *month,u32 *year);
void DisplayRTCDate(u32 sate,u32 month,u32 year);
void SetRTCDay(u32 dow);
void Get_RTCDay(s32 *dow);
void DisplayRTCDay(u32 day);
void rtc_display(void);
void rtc_edit(void);
u32 valid_date(void);
u32 leap_year(u32 year);
extern u32 rtc_data[6];
void display_time(void);
void display_datetime(void);
#endif

