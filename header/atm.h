
/*ATM configuration*/
#define ATM_ACC_NUM  2114
#define ATM_DEFAULT_PIN 1234
#define ATM_INITIAL_BALANCE 10000
#define ATM_MAX_ATTEMPTS 3
#define ATM_MAX_HISTORY 5
/*ATM function declarations*/
void atm_init(void);
int atm_login(void);
void atm_balance(void);
void atm_withdraw(void);
void atm_deposit(void);
void atm_change_pin(void);
void atm_history(void);
void atm_log(const char *event,unsigned long amount,const char *status);
