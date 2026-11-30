# ATM-SIMULATOR-WITH-REAL-TIME-TRANSACTION-LOGGING
An embedded systems ATM Simulator developed using LPC2148 ARM7 and Embedded C. Features include LCD menu display, 4x4 keypad input, UART communication and transaction logging, internal RTC for date/time, secure PIN authentication, balance enquiry, cash withdrawal, deposit, PIN change and transaction history.
# LPC2148-ATM-Simulator

An LPC2148 ARM7-based ATM Simulation System developed using Embedded C, featuring PIN-based authentication, balance enquiry, cash deposit, withdrawal, PIN change, transaction history, RTC-based date and time display, UART transaction logging, LCD and keypad interfacing, and buzzer alerts.

![ATM Simulator Block Diagram](atm_block_diagram.png)

# 🏧 LPC2148 ATM Simulator – Embedded Banking Transaction System

## 📌 Project Overview

**ATM Simulator** is an embedded systems project developed using the **LPC2148 ARM7 microcontroller** and Embedded C.

The system simulates the basic operations of an Automated Teller Machine (ATM), providing an interactive interface for users to perform banking transactions.

It integrates keypad-based PIN authentication, LCD display, UART communication, Real-Time Clock (RTC), buzzer alerts, and transaction management into a single embedded platform.

The project demonstrates the implementation of banking operations using ARM7 microcontroller peripherals and embedded programming concepts.

## 🎯 Objectives

- Implement secure PIN-based authentication.
- Provide balance enquiry functionality.
- Perform cash deposit and withdrawal operations.
- Allow users to change their ATM PIN.
- Maintain and display recent transaction history.
- Display the current date and time using the internal RTC.
- Implement UART communication for transaction logging.
- Generate buzzer alerts for invalid authentication attempts.
- Provide an interactive user interface using LCD and keypad.

## ⚙️ Block Diagram

![ATM Simulator Block Diagram](atm_block_diagram.png)

## ⚙️ Hardware Requirements

| Component | Purpose |
|---|---|
| LPC2148 (ARM7) | Main microcontroller |
| 16×2 LCD | Displays menus, balance and transaction details |
| 4×4 Keypad | PIN entry and user interaction |
| Internal RTC | Maintains date and time |
| UART Interface | Serial communication and transaction logging |
| Buzzer | Audio alerts for invalid operations |
| External Switch | RTC configuration and interrupt control |
| Power Supply | Provides power to the system |

## 💻 Software Requirements

- Embedded C
- Keil µVision IDE
- Flash Magic
- LPC2148 device support
- UART Serial Terminal

## 🏗️ Project Flow Chart

The LPC2148 acts as the central controller and coordinates all input and output peripherals.

The system initializes the LCD, keypad, UART, RTC, and other peripherals before starting the authentication process.

After successful authentication, users can access the available ATM operations.

![ATM Simulator Flow Chart](atm_flowchart.png)

## 🔄 Working Principle

### 1. System Initialization

- The LPC2148 initializes the required peripherals.
- LCD, keypad, UART, RTC, and buzzer configurations are performed.
- The system displays the ATM initialization message.
- The current date and time are displayed using the internal RTC.

### 2. PIN-Based Authentication

- The user enters the ATM PIN using the 4×4 keypad.
- The controller verifies the entered PIN.
- Access is granted only after successful authentication.
- A maximum of three incorrect attempts is permitted.
- The buzzer generates an alert for invalid login attempts.
- After exceeding the permitted attempts, the system restricts further login attempts.

### 3. ATM Operations

After successful authentication, the ATM menu provides the following operations:

**Balance Enquiry**
- Displays the available account balance on the LCD.
- Allows users to check their current balance.

**Cash Withdrawal**
- Allows users to enter the withdrawal amount.
- Checks the available balance before processing.
- Prevents invalid withdrawals and insufficient-balance transactions.
- Updates the account balance after a successful withdrawal.

**Cash Deposit**
- Allows users to enter the deposit amount through the keypad.
- Adds the deposited amount to the existing balance.
- Displays the updated account balance.

**PIN Change**
- Allows users to change their existing ATM PIN.
- Verifies the new PIN through confirmation.
- Updates the PIN after successful validation.

**Transaction History**
- Maintains the recent transaction records.
- Stores transaction details such as event, amount, and status.
- Displays transaction information through the UART serial terminal.

### 4. RTC-Based Date and Time Display

- Uses the internal RTC peripheral of LPC2148.
- Displays the current date and time during system initialization.
- Updates the date and time after every transaction.
- Provides RTC configuration through an external interrupt mechanism.

### 5. UART Transaction Logging

- UART0 is used for serial communication.
- Displays transaction details through a serial terminal.
- Logs successful and unsuccessful transactions.
- Provides transaction status and account operation details for monitoring.

### 6. LCD and Buzzer Indication

- LCD displays ATM menus, authentication messages, balance, and transaction status.
- Buzzer provides audio alerts during invalid login attempts and error conditions.
- The keypad allows users to navigate through the ATM menu and enter transaction details.

### 7. Interrupt Handling

- External interrupt is used to activate RTC configuration mode.
- Allows date and time settings to be updated through keypad interaction.
- Provides interrupt-based control for additional system operations.

## ✨ Key Features

- Secure PIN-based authentication.
- Maximum three incorrect login attempts.
- Balance enquiry.
- Cash deposit and withdrawal.
- PIN change functionality.
- Recent transaction history.
- RTC-based date and time display.
- UART-based transaction logging.
- LCD-based interactive interface.
- Keypad-based user input.
- Buzzer alerts for invalid authentication.
- External interrupt-based RTC configuration.
- Modular embedded C programming.

## 🚀 Applications

- Embedded banking simulation systems.
- ATM operation demonstrations.
- Microcontroller-based banking applications.
- Embedded systems training and education.
- ARM7 peripheral interfacing experiments.

## 🔮 Future Enhancements

- EEPROM integration for persistent account data storage.
- GSM integration for transaction SMS notifications.
- RFID-based user authentication.
- Fingerprint-based authentication.
- Multiple account management.
- Integration of a real cash dispensing mechanism.
- Advanced security features and transaction monitoring.

## 🎓 Conclusion

The LPC2148 ATM Simulator provides an interactive implementation of basic ATM banking operations using the ARM7 microcontroller.

By integrating PIN authentication, balance management, cash transactions, transaction history, RTC, UART communication, LCD interfacing, keypad interfacing, and interrupt handling, the project demonstrates the practical application of **Embedded C programming, ARM7 architecture, peripheral interfacing, and embedded system design**.

---

## 👩‍💻 Technologies Used

`Embedded C` `ARM7` `LPC2148` `Keil µVision` `LCD Interfacing` `Keypad Interfacing` `UART` `RTC` `External Interrupts` `GPIO` `Buzzer`

**Project:** LPC2148 ATM Simulator – Embedded Banking Transaction System

**Domain:** Embedded Systems

**Controller:** LPC2148 ARM7

**Programming Language:** Embedded C
