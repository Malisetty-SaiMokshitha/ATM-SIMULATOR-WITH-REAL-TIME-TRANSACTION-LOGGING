#include <LPC21xx.h>
#include "atm.h"
#include "types.h"
#include "lcd.h"
#include "kpm.h"
#include "rtc.h"
#include "delay.h"
#include "uart.h"
#include "interrupt.h" 
#include "buzzer.h"
/* handle rtc interrupt*/
int logged_in =0;
static void handle_rtc_interrupt(void)
{
	if(interrupt_flag==1)
	{
		interrupt_flag=0;
		CmdLCD(0x01);
		CmdLCD(0x80);
		StrLCD("RTC Edit Mode");
		delay_ms(1000);
		rtc_edit();
		CmdLCD(0x01);
		CmdLCD(0x80);
		StrLCD("RTC Updated");
		delay_ms(1000);
		rtc_display();
		delay_ms(1500);
		CmdLCD(0x01);
	}
}
//main function

int main(void)
{
    u8 choice;					  
    int login_status=0;
    //Initialise peripherals
  //  InitLCD();
	InitKPM();
	RTC_Init();
	UART0_Init();
	eint0_init();
	buzzer_init();
	atm_init();
	  InitLCD();
	rtc_display();
	delay_ms(200);
	CmdLCD(0x01);
    while(1)
    {
        //login
		handle_rtc_interrupt();
        login_status = atm_login();
        if(login_status == -1  || interrupt_flag== 1)
		{
			handle_rtc_interrupt();
			continue;
		}
          if(login_status == 0)
            continue;
			logged_in=1;
         //ATM menu
         while(logged_in)
         {
		 handle_rtc_interrupt();
         CmdLCD(0x01);
         CmdLCD(0x80);
         StrLCD("1.Bal 2.WD");
         CmdLCD(0xC0);
         StrLCD("3.Dep 4.More");
         //Read menu choice from keypad
         choice = KeyScan();
         delay_ms(200);
		 if(interrupt_flag == 1)
		 {
		 handle_rtc_interrupt();
		 continue;
		 }
         switch(choice)
         {
            case '1':
                atm_balance();
                break;
            case '2':
                atm_withdraw();
                break;
            case '3':
                atm_deposit();
                break;
            case '4':
			//more menu
                CmdLCD(0x01);
                CmdLCD(0x80);
                StrLCD("1.Change pin");
                CmdLCD(0xc0);
                StrLCD("2.History,3.logout");
                choice=KeyScan();
				delay_ms(2000);
				 if(interrupt_flag ==1)
				 {
				 	handle_rtc_interrupt();
					break;
				}
               // delay_ms(2000);
                if(choice == '1')
                {
                    atm_change_pin();
                }
                else if(choice =='2')
                {
                    atm_history();
                }
                else if(choice == '3')
				{
				CmdLCD(0x01);
				 CmdLCD(0x80);
				 StrLCD("logging out");
				 atm_log("Logout",0,"Success");
				 delay_ms(1000);
				 display_datetime();
				 delay_ms(1000);
				 logged_in=0;
                
				}	
				else
                {
                    CmdLCD(0x01);
                    StrLCD("Invalid choice");
					delay_ms(1000);
                 }
            }
            //wait for a KEY before returning to the manu
            delay_ms(2000);
            if(interrupt_flag==1)
			handle_rtc_interrupt();
			delay_ms(500);
            }
        }
	//	return 0;
 }

