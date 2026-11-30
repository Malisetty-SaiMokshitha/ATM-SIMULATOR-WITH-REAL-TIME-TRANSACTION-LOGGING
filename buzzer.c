#include "buzzer.h"
#include "delay.h"
void buzzer_init(void)
{
    
	IODIR1|=(1<<BUZZER_PIN);
	IOCLR1=(1<<BUZZER_PIN);
	
}
void buzzer_on(void)
{
	IOSET1=BUZZER_PIN;
}
void buzzer_off(void)
{
IOCLR1=BUZZER_PIN;
}
void buzzer_beep(u32 count)
{
	while(count--)
	{
		buzzer_on();
		delay_ms(100);
		buzzer_off();
		delay_ms(100);
	}
}
