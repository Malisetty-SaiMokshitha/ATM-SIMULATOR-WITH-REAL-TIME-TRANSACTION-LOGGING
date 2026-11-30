#ifndef EINT0_H
#define EINT0_H
#include "types.h"
#define EINT0_VIC_CHN 15
extern volatile u32 interrupt_flag;
void eint0_init(void);
void eint0_isr(void)__irq;
//void rtc_edit(void);
u32 valid_date(void);
#endif
