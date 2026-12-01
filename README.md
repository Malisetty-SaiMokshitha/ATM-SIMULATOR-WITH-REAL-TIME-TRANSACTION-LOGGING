# 💳 ATM Simulator with Real-Time Transaction Logging using LPC2148

```{=html}
<p align="center">
```
`<b>`{=html}ARM7 \| Embedded C \| LPC2148 \| UART0 \| RTC`</b>`{=html}
```{=html}
</p>
```
```{=html}
<p align="center">
```
An Embedded C-based ATM simulation system featuring PIN authentication,
transaction management, RTC-based timestamps, and UART transaction
logging.
```{=html}
</p>
```

------------------------------------------------------------------------

## 📌 1. Project Overview

The **ATM Simulator with Real-Time Transaction Logging** is an embedded
systems project developed using the **LPC2148 ARM7 microcontroller** and
Embedded C.

This project simulates basic ATM operations such as user authentication,
balance enquiry, cash withdrawal, cash deposit, PIN change, and
transaction history.

The system uses a 16×2 LCD to display information, a 4×4 matrix keypad
for user input, the internal Real-Time Clock (RTC) to maintain date and
time, and UART0 communication to transmit transaction details to a
computer's serial terminal.

An external interrupt is used to access the RTC date and time editing
functionality.

## 🎯 2. Project Objectives

-   Develop an ATM simulation system using the LPC2148 microcontroller.
-   Implement PIN-based user authentication.
-   Perform cash withdrawal and deposit operations.
-   Display the available account balance.
-   Maintain transaction history.
-   Implement RTC-based date and time.
-   Transmit transaction details through UART.
-   Implement external interrupt functionality.

## ✨ 3. Project Features

-   PIN-based login authentication.
-   Three-attempt login restriction.
-   Balance enquiry.
-   Cash withdrawal.
-   Cash deposit.
-   PIN change functionality.
-   Transaction history (maximum 10 transactions).
-   Real-time clock using the internal RTC.
-   External interrupt for RTC editing.
-   UART-based transaction logging.
-   LCD-based user interface.
-   Buzzer indication for alerts.

## 🔧 4. Hardware Requirements

  Component                      Purpose
  ------------------------------ ----------------------------
  LPC2148 ARM7 Microcontroller   Main controller
  16×2 LCD Display               Displaying ATM information
  4×4 Matrix Keypad              User input
  Internal RTC                   Date and time management
  Buzzer                         Audio indication
  Push Button                    External interrupt input
  USB-to-UART Interface          Serial communication

## 💻 5. Software Requirements

-   Keil µVision IDE
-   Embedded C Programming
-   Flash Magic
-   UART Serial Terminal

## 🏗️ 6. System Architecture

The LPC2148 microcontroller acts as the main controller of the ATM
system.

The keypad is used to enter the PIN and select ATM operations. The LCD
displays messages and account details. The internal RTC maintains date
and time information, while UART0 transmits transaction details to the
computer's serial terminal.

### 📊 System Block Diagram

Add your system block diagram image to the `images` folder and use the
filename shown below (or update the path to match your actual filename).

![ATM System Block Diagram](images/system_block_diagram.png)

### ⚙️ Working Principle

1.  The user enters the PIN using the keypad.
2.  The LPC2148 checks the entered PIN.
3.  After successful login, the ATM displays the available operations.
4.  The user selects balance enquiry, withdrawal, deposit, or
    transaction history.
5.  The RTC provides the current date and time.
6.  Transaction details are transmitted through UART0.
7.  The LCD displays the transaction result.

## 🔌 7. Hardware Interfacing

### 🖥️ 7.1 LCD Interfacing

A 16×2 LCD is used to display ATM messages, PIN entry prompts, account
balance, and transaction status.

  LCD Pin   LPC2148 Pin
  --------- -------------
  D0--D7    P0.8--P0.15
  RS        P0.16
  RW        P0.17
  EN        P0.18

### 🔢 7.2 Keypad Interfacing

A 4×4 matrix keypad is used to enter the ATM PIN, select menu options,
and enter transaction amounts.

  Keypad Pin   LPC2148 Pin
  ------------ -------------
  Row 1        P1.16
  Row 2        P1.17
  Row 3        P1.18
  Row 4        P1.19
  Column 1     P1.20
  Column 2     P1.21
  Column 3     P1.22
  Column 4     P1.23

**Working:**

1.  The microcontroller scans the keypad rows and columns.
2.  When a key is pressed, the corresponding row and column are
    identified.
3.  The pressed key value is returned to the ATM program.
4.  The entered value is processed according to the selected operation.

### 🕒 7.3 Real-Time Clock (RTC) Interfacing

The internal RTC of the LPC2148 is used to maintain the current date and
time.

**Working:**

1.  The RTC is initialized during system startup.
2.  It maintains the current date and time.
3.  When a transaction occurs, the ATM reads the RTC values.
4.  Date and time are included in the transaction log.
5.  An external interrupt provides access to the RTC editing menu.

### 📡 7.4 UART0 Interfacing

UART0 (Universal Asynchronous Receiver/Transmitter) is used for serial
communication between the LPC2148 and the computer.

**UART Pin Connections:**

  UART Signal   LPC2148 Pin
  ------------- -------------
  TXD0          P0.0
  RXD0          P0.1

**UART Configuration:**

  Parameter   Value
  ----------- -------
  Baud Rate   9600
  Data Bits   8
  Parity      None
  Stop Bits   1

Transaction details are transmitted through UART0 and displayed on the
computer's serial terminal.

### 🔔 7.5 Buzzer Interfacing

A buzzer is connected to the LPC2148 to provide audio alerts during ATM
operations.

  Component   LPC2148 Pin
  ----------- -------------
  Buzzer      P0.19

The buzzer is controlled through the LPC2148 GPIO pin and provides an
alert during the ATM lock condition.

### ⚡ 7.6 External Interrupt Interfacing

External Interrupt 1 (EINT1) is used to access the RTC date and time
editing functionality.

  Signal   LPC2148 Pin
  -------- -------------
  EINT1    P0.3

When the interrupt button is pressed, the microcontroller detects the
interrupt and executes the corresponding interrupt service routine.

## 🏧 8. ATM Operations

### 🔐 8.1 User Authentication

-   The user enters the PIN using the keypad.
-   The system verifies the entered PIN.
-   If the PIN is correct, the ATM menu is displayed.
-   If the PIN is incorrect, another attempt is provided.
-   After three incorrect attempts, the ATM enters the lock condition.

### 💰 8.2 Balance Enquiry

-   The user selects the balance enquiry option.
-   The current account balance is retrieved.
-   The balance is displayed on the LCD.

### 💸 8.3 Cash Withdrawal

-   The user selects the withdrawal option.
-   The withdrawal amount is entered using the keypad.
-   The system checks whether the amount is a multiple of 100.
-   It also checks whether sufficient balance is available.
-   If all conditions are satisfied, the amount is deducted from the
    account balance.

### 💵 8.4 Cash Deposit

-   The user selects the deposit option.
-   The deposit amount is entered using the keypad.
-   The system checks whether the amount is a multiple of 100.
-   If valid, the amount is added to the account balance.

### 📜 8.5 Transaction History

The system maintains transaction details for later reference.

Transaction history includes:

-   Transaction type
-   Transaction amount
-   Updated account balance
-   Transaction date
-   Transaction time

The project maintains a maximum history of 10 transactions.

### 🔑 8.6 PIN Change

The user can change the existing ATM PIN through the PIN change option.
The system verifies the required PIN inputs before updating the PIN.

### 📊 8.7 Transaction Logging

Whenever a transaction is performed:

1.  The user performs a transaction such as deposit or withdrawal.
2.  The system updates the account balance.
3.  The RTC provides the current date and time.
4.  Transaction details are prepared.
5.  UART0 transmits the details to the computer.
6.  The transaction information is displayed on the serial terminal.

## 🔄 9. ATM Program Flowchart

The overall working sequence of the ATM system is:

1.  System initialization.
2.  LCD, keypad, UART0, RTC, and buzzer initialization.
3.  Display welcome message.
4.  Enter PIN through the keypad.
5.  Verify the entered PIN.
6.  Display the ATM menu after successful authentication.
7.  Select the required ATM operation.
8.  Execute balance enquiry, withdrawal, deposit, or transaction
    history.
9.  Update the account balance where required.
10. Read RTC date and time.
11. Log transaction details through UART0.
12. Ask whether the user wants to continue.
13. Return to the menu or exit the system.

Add your flowchart image to the `images` folder and update the filename
if necessary.

![ATM Program Flowchart](images/atm_flowchart.png)

## 🧩 10. Software Architecture

The project is developed using Embedded C and divided into multiple
modules. Each module performs a specific function, making the program
easier to understand, maintain, and debug.

### Software Module Diagram

``` text
                         main.c
                            |
          +-----------------+-----------------+
          |                 |                 |
        atm.c             rtc.c          interrupt.c
          |                 |                 |
    ATM operations     Date and time     EINT handling
          |
   +------+------+------+
   |      |      |      |
 lcd.c  kpm.c  uart.c  buzzer
                         |
                      delay.c
```

### Description of Software Modules

  Module        Responsibility
  ------------- -------------------------------------------
  main.c        Main program execution
  atm.c         ATM operations and transaction management
  lcd.c         LCD display control
  kpm.c         Keypad input handling
  rtc.c         Date and time management
  uart.c        Serial communication
  interrupt.c   External interrupt handling
  delay.c       Delay generation

## 📂 11. Project Folder Structure

The source code is organized into separate source and header files based
on functionality.

``` text
ATM-Simulator-LPC2148/
│
├── README.md
│
├── source_files/
│   ├── main.c
│   ├── atm.c
│   ├── interrupt.c
│   ├── rtc.c
│   ├── uart.c
│   ├── kpm.c
│   ├── lcd.c
│   └── delay.c
│
├── header_files/
│   ├── atm.h
│   ├── interrupt.h
│   ├── rtc.h
│   ├── uart.h
│   ├── uart_defines.h
│   ├── kpm.h
│   ├── kpm_defines.h
│   ├── lcd.h
│   ├── lcd_defines.h
│   ├── delay.h
│   ├── defines.h
│   └── types.h
│
├── images/
│   ├── system_block_diagram.png
│   └── atm_flowchart.png
│
└── videos/
    ├── atm_demo.mp4
    └── transaction_logging.mp4
```

## 🧪 12. Testing and Results

The ATM Simulator was tested to verify the functionality of different
operations and hardware components.

### Test Cases

  -----------------------------------------------------------------------
  Test Case                           Expected Result
  ----------------------------------- -----------------------------------
  Correct PIN                         ATM menu should be displayed

  Incorrect PIN                       Error message should be displayed

  Three incorrect attempts            ATM lock alert should be activated

  Balance Enquiry                     Current balance should be displayed

  Cash Withdrawal                     Account balance should be updated

  Cash Deposit                        Account balance should be updated

  Transaction History                 Stored transactions should be
                                      displayed

  UART Communication                  Transaction details should appear
                                      on the serial terminal

  RTC Functionality                   Date and time should be available
                                      for transaction logging

  External Interrupt                  Interrupt routine should execute
                                      when the button is pressed
  -----------------------------------------------------------------------

### Observed Results

-   LCD displays ATM messages and transaction details.
-   Keypad accepts user input.
-   PIN verification controls access to ATM operations.
-   Deposit and withdrawal operations update the account balance.
-   RTC provides timestamp information.
-   UART0 transmits transaction details to the serial terminal.
-   Buzzer provides an audio alert during the lock condition.

## ⚠️ 13. Project Limitations

1.  The project uses a predefined account number and PIN.
2.  The account balance is maintained in program memory and is not
    connected to a real banking database.
3.  Transaction history can store a maximum of 10 transactions.
4.  The system does not support real bank transactions or online payment
    services.
5.  External interrupt functionality depends on the connected hardware
    button.
6.  UART transaction logging requires a serial terminal and a proper
    communication connection.
7.  The ATM lock mechanism is a demonstration feature and does not
    provide a real 24-hour security lock.
8.  The project does not include advanced banking security features such
    as encryption or biometric authentication.

## 🚀 14. Future Enhancements

1.  **Multiple User Accounts:** Support multiple users with separate
    account details and PINs.
2.  **EEPROM Storage:** Store account details and transaction history in
    non-volatile memory.
3.  **Improved Security:** Add PIN encryption and stronger
    authentication methods.
4.  **Biometric Authentication:** Integrate fingerprint authentication
    for secure access.
5.  **GSM Communication:** Send transaction notifications through SMS.
6.  **Advanced Display:** Use a graphical LCD or OLED display for a
    better user interface.
7.  **Database Integration:** Store transaction records in an external
    database.
8.  **Additional ATM Operations:** Implement fund transfer and
    mini-statement features.

## 📚 15. Learning Outcomes

Through this project, the following technical skills and concepts were
learned:

1.  Understanding the LPC2148 ARM7 microcontroller architecture.
2.  Developing embedded applications using Embedded C.
3.  Interfacing a 16×2 LCD with a microcontroller.
4.  Understanding 4×4 matrix keypad scanning.
5.  Working with the internal Real-Time Clock (RTC).
6.  Configuring UART0 for serial communication.
7.  Implementing external interrupts and interrupt service routines.
8.  Understanding GPIO pin configuration and control.
9.  Dividing embedded software into multiple modules.
10. Implementing ATM operations and real-time transaction logging.

## 🎓 16. Conclusion

The **ATM Simulator with Real-Time Transaction Logging using LPC2148**
is an embedded systems project developed using Embedded C.

The project demonstrates basic ATM operations such as PIN verification,
balance enquiry, cash withdrawal, cash deposit, PIN change, and
transaction history.

The LPC2148 microcontroller controls the connected peripherals,
including the LCD, keypad, RTC, buzzer, and UART0.

The RTC provides date and time information, while UART0 enables
real-time transaction logging on a serial terminal.

This project provides practical experience in microcontroller
programming, hardware interfacing, peripheral configuration, interrupt
handling, UART communication, and embedded system development.

------------------------------------------------------------------------

```{=html}
<p align="center">
```
`<b>`{=html}Technologies Used`</b>`{=html}`<br>`{=html} Embedded C \|
ARM7 \| LPC2148 \| Keil µVision \| UART0 \| RTC \| LCD \| 4×4 Keypad \|
External Interrupts
```{=html}
</p>
```
```{=html}
<p align="center">
```
`<b>`{=html}Project Domain:`</b>`{=html} Embedded Systems
```{=html}
</p>
```
