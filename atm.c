#include<LPC21xx.h>
#include "atm.h"
#include "interrupt.h"
#include "lcd.h"
#include "types.h"
#include "kpm.h"
#include "uart.h"
#include "kpm_defines.h"
#include "delay.h"
#include "buzzer.h"
#include "rtc.h"
#include "lcd_defines.h"
/* global ATM variables*/
static unsigned int pin=ATM_DEFAULT_PIN;
static unsigned int accnum=ATM_ACC_NUM;
static unsigned long balance=ATM_INITIAL_BALANCE;
static int attempts=0;

/* transaction history structure*/

typedef struct
    {
    char event[20];
	char status[12];
    unsigned long amount;
    }ATM_HISTORY;

static ATM_HISTORY
	txn_history[ATM_MAX_HISTORY];
static int history_count=0;
static int history_index=0;

/*Convert unsigned long to string*/

static void number_to_string(unsigned long num,char *str)
{
    char temp[20];
    int i=0,j;
    if(num==0)
    {
        str[0]='0';
        str[1]='\0';
        return;
     }
     while(num>0)
     {
        temp[i++]=(char)('0'+num %10);
        num/=10;
      }
      for(j=0;j<i;j++)
      str[j]=temp[i-j-1];
      str[i]='\0';
 }
 //display of two strings on lcd
 static void 
 atm_message(char *line1,char *line2)
 {
 //clear lcd
    CmdLCD(0x01);
    CmdLCD(0x80);
    StrLCD(line1);
    CmdLCD(0xc0);
    StrLCD(line2);
 }
 /*copy string into destination*/
 static void copy_string(char *dest,const char *src,int max)
 {
 	int i=0;
	while(src[i]!= '\0' && i<max-1)
	{
		dest[i]=src[i];
		i++;
	}
	dest[i]='\0';
}
 //Initialise ATM
 void atm_init(void)
 {
 	accnum=ATM_ACC_NUM;
    pin=ATM_DEFAULT_PIN;
    balance = ATM_INITIAL_BALANCE;
    attempts=0;
    history_count=0;
    history_index=0;
    atm_message("ATMSYS","INITIALISING");
	//CmdLCD(0x01);
	delay_ms(2000);
	display_datetime();
}
/*login*/
int atm_login(void)
{
    unsigned int entered_pin;
	unsigned int entered_acc;
 while(1)
 {
 	if(interrupt_flag == 1)
	return -1;
    if(attempts >= ATM_MAX_ATTEMPTS)
    {
    	atm_message("ATM BLOCKED","Try later");
		buzzer_beep(5);
		delay_ms(1000);
		attempts=0;
		CmdLCD(0x01);
		display_datetime();
		   	return 0;
     }
   	atm_message("enter accnum","");
	entered_acc=Readnum();
	if(interrupt_flag==1)
	return -1;
	if(entered_acc == accnum)
	{
	    atm_message("Enter PIN","");
   		entered_pin=Readnum();
  // delay_ms(200);
  		if(interrupt_flag ==1)
		return -1;
  		 if(entered_pin == pin)
   		{
        	attempts=0;
       		atm_message("login successful","Welcome");
			atm_log("Login",0,"Success");
			buzzer_beep(1);
			delay_ms(2000);
			CmdLCD(0x01);
			display_datetime();
		  	return 1;
   		}
	}
	attempts++;
	atm_log("Login",0,"failed");
   		if(attempts >=ATM_MAX_ATTEMPTS)
		{
   			atm_message("ATM BLOCKED","Too many tries");
			buzzer_beep(5);
			delay_ms(2000);
			return 0;
		}		
   			atm_message("Wrong details","try again");
			buzzer_beep(2);
			delay_ms(2000);
   			//return 0;
  }
}
/*balance enquiry*/
void atm_balance(void)
{
    char str[20];
    number_to_string(balance,str);
	CmdLCD(0x01);
		display_datetime();
    atm_message("Available balance",str);
    atm_log("Balance check",0,"Success");
	delay_ms(2000);
	CmdLCD(0x01);
	display_datetime();
}
/*Withdraw money*/
void atm_withdraw(void)
{
    unsigned long amount;
    char str[20];
    atm_message("Withdraw Amt","Enter amt");
	delay_ms(1000);
    amount=Readnum();
	if(interrupt_flag ==1)
	return;
       if((amount<100 )|| (amount%100 != 0)||(amount == 0)){

	    atm_log("Withdrawal Amt",amount,"Enter valid amount");
        atm_message("Invalid amt","Try again");
		buzzer_beep(2);
		CmdLCD(0x01);
		display_datetime();
		}
        else if(amount>balance){
		atm_log("withdrawal failed",amount,"Insufficient Balance");
        atm_message("Insufficient","Balance");
		buzzer_beep(2);
		CmdLCD(0x01);
		display_datetime();
		}
        else
        {
            balance-=amount;
            number_to_string(balance,str);
            atm_log("Withdrawal",amount,"Success");
            atm_message("withdrawsuccess",str);
			buzzer_beep(1);
			CmdLCD(0x01);
			display_datetime();
         }
}
//deposit money
void atm_deposit(void)
{
    unsigned long amount;
    char str[20];
    atm_message("Deposit","Amount");
	delay_ms(1000);
    amount=Readnum();
    if(interrupt_flag ==1)
	return;
    if((amount <100)||(amount % 100 != 0))
    {    atm_log("Deposit",amount,"Invalid");
        atm_message("Invalid amt","Try again");
		buzzer_beep(2);
    }
    else if(amount > ~0UL- balance)
    {	 atm_log("Deposit",amount,"failed");
        atm_message("Amt is large","try again");
		buzzer_beep(2);
    }
    else
    {
        balance += amount;
        number_to_string(balance,str);
        atm_log("Deposit",amount,"Success");
        atm_message("dep success",str);
		buzzer_beep(1);
     
     }
}
//change pin
void atm_change_pin(void)
{
    unsigned int old_pin,new_pin,confirm_pin;
	CmdLCD(0x01);
	display_datetime();
    atm_message("Enter old pin","");
    old_pin=Readnum();
    delay_ms(200);
	if(interrupt_flag ==1)
	return;
    if(old_pin != pin)
    {
	atm_log("PIN Change",0,"Failed");
        atm_message("Wrong pin","Access deny");
		buzzer_beep(2);
        return;
     }
     atm_message("Enter new pin","");
     new_pin=Readnum();
     if(interrupt_flag ==1)
	 return;
     if(new_pin >9999U)
     {
        atm_message("invalid pin","max 4 digits");
        buzzer_beep(2);
		return;
     }
     atm_message("confirm new pin","");
     confirm_pin=Readnum();
     //delay_ms(2000);
	   if(interrupt_flag == 1)
	   return ;
     if(new_pin != confirm_pin)
     {
	 	atm_log("PIN change",0,"Failed");
        atm_message("PIN mimatch","try again");
        buzzer_beep(2);
		return;
     }
     pin=new_pin;
     atm_log("PIN CHANGED",0,"Success");
     atm_message("PIN CHANGED","SUCCESSFULLY");
	 CmdLCD(0x01);
	 display_datetime();
	 buzzer_beep(1);
}
//display transaction history
void atm_history(void)
{
    int i,index;
    char amount_str[20];
    if(history_count == 0)
    {
		atm_log("transaction",0,"History empty");
        atm_message("Transaction","History empty");
		CmdLCD(0x01);
		display_datetime();
        return;
    }
    for(i=0;i<history_count;i++)
    {
        index=(history_index -1 -i
                     +ATM_MAX_HISTORY)%(ATM_MAX_HISTORY);
        number_to_string(txn_history[index].amount,amount_str);

		/* display transaction event and amount*/
        atm_message(txn_history[index].event,amount_str);
        delay_ms(2000);
		/* send history to uart				 */
		U0_TxStr("\r\n--------------\r\n");
		U0_TxStr(txn_history[index].event);
		U0_TxStr("\r\nAmount:");
		U0_TxStr(amount_str);
		U0_TxStr("\r\nStatus:");
		U0_TxStr(amount_str);
		U0_TxStr("\r\nStatus:");
		U0_TxStr(txn_history[index].status);
		U0_TxStr("\r\n---------------\r\n");
		delay_ms(2000);
		if(interrupt_flag==1)
		return;
     }
	 /*display transaction status*/
	 atm_message("Status:",txn_history[index].status);
	 delay_ms(1000);
	 if(interrupt_flag == 1)
	 return;
	 
	 CmdLCD(0x01);
	 display_datetime();
}
//Store transaction history	and send uart log



void atm_log(const char *event,unsigned long amount,const char *status)
{
    
	u32 date,month,year;
	u32 hour,minute,second;
	char balance_str[20];
	char amount_str[20];
    if(event == 0||status == 0)
    return;
	//read rtc date
	GetRTCDateInfo(&date,&month,&year);
	//read rtc time
	GetRTCTimeInfo(&hour,&minute,&second);

	/* store status and event*/

	copy_string(txn_history[history_index].event,event,
	sizeof(txn_history[history_index].event));
		/*circular history buffer*/
		history_index=(history_index+1)	% ATM_MAX_HISTORY;
		if(history_count < ATM_MAX_HISTORY)
            history_count++;
			//conmvert values into strings

			number_to_string(amount,amount_str);
			number_to_string(balance,balance_str);
			/*UART LOG OUTPUT */

			U0_TxStr((s8 *)"[DATE:");
			UART0_Two_Digits(date);
			UART0_Tx('/');
			UART0_Two_Digits(month);
			UART0_Tx('/');
			U0_TxU32(year);
			U0_TxStr("\r\n");
			U0_TxStr((s8 *)"TIME:");
			UART0_Two_Digits(hour);
			UART0_Tx(':');
			UART0_Two_Digits(minute);
			UART0_Tx(':');
			UART0_Two_Digits(second);
			U0_TxStr("\r\n");
			U0_TxStr("EVENT:");
			U0_TxStr((s8 *)event);
			U0_TxStr("\r\n");
			U0_TxStr((s8 *)"AMOUNT:");
			U0_TxStr((s8 *)amount_str);
			U0_TxStr("\r\n");
			U0_TxStr((s8 *)"BALANCE:");
			U0_TxStr((s8 *)balance_str);
			U0_TxStr("\r\n");
			U0_TxStr((s8 *)"STATUS:");
			U0_TxStr((s8 *)status);
			U0_TxStr((s8 *)"]\r\n"); 	
}



