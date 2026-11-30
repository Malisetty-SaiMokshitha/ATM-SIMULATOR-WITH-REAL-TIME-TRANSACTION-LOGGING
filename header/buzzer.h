#ifndef BUZZER_H
#define BUZZER_H
#include <LPC21xx.h>
#include "types.h"
#define BUZZER_PIN 30
void buzzer_init(void);
void buzzer_on(void);
void buzzer_off(void);
void buzzer_beep(u32 count);
#endif

