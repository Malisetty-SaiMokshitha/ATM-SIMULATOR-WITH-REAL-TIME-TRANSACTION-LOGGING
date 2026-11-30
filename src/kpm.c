//kpm.c
#include <LPC21xx.h>
#include "defines.h"
#include "types.h"
#include "kpm_defines.h"
#include "lcd.h"
#include "delay.h"
#include "interrupt.h"

extern u8 kpmLUT[][4];
u32 ColScan(void)
{
        u32 status;
        status=READNIBBLE(IOPIN1,COL0);
        return ((status<15) ? 0 : 1);
}

u32 RowCheck(void)
{
        u32 r;
        for(r=0;r<=3;r++)
        {
                WRITENIBBLE(IOPIN1,ROW0,~(1<<r));
                if(ColScan()==0)
                {
                        break;
                }
        }
        WRITENIBBLE(IOPIN1,ROW0,0);
        return r;
}

u32 ColCheck(void)
	   {
        u32 c;
        for(c=0;c<=3;c++)
        {
                if(READBIT(IOPIN1,COL0+c)==0)
                        break;
        }
        return c;
}

u8 KeyScan(void)
{
         u32 row,col;
         u8 keyV;
         while(ColScan())
		 {
		 	if(interrupt_flag == 1)
			return 0;
		 }
         delay_ms(200);
		 if(interrupt_flag==1)
		 return 0;
   row=RowCheck();
   col=ColCheck();
   if(row >3 ||	col>3)
   return 0;
   keyV=kpmLUT[row][col];
   while(ColScan() == 0)
   {
   	if(interrupt_flag ==1)
   	return 0;
   }
   delay_ms(20);
   return keyV;
}

void InitKPM(void)
{
        //all rows grounded(output)
        IODIR1|=15<<ROW0;
        //all cols high (input)
        //IODIR1 &=~(15<<COL0); //default
}                        
u32 Readnum()
{
    u32 num=0; 
    u8 key;
    while(1)
    {
        key=KeyScan();
		if(interrupt_flag==1)
		return 0;
        delay_ms(200);
 
    if((key>='0' )&& (key <= '9'))
    {
      num =(num*10)+key-'0';
      CmdLCD(0xc0);
      StrLCD("        ");
      CmdLCD(0xc0);
      U32LCD(num);
      delay_ms(200);
       }
    else if(key == '#')
    {
    break;
    }
    else if(key == '*')
    {
        num=num/10;
        CmdLCD(0x10);
        CharLCD(' ');
        CmdLCD(0x10);
    }
    }
    return num;
    
}
u8 kpmLUT[4][4]=
{
        {'1','2','3','A'},
        {'4','5','6','B'},
        {'7','8','9','C'},
        {'*','0','#','D'}
};
                                
