# 🔐Smart-Lab-Guardian
SmartLab Guardian is an LPC2148-based embedded system that provides secure laboratory access using keypad authentication, RTC-based scheduling, IR remote control, and interrupt-driven emergency shutdown. Developed using Embedded C to enhance laboratory safety, security, and automation.
![SmartLab Guardian](smart.png)
# 📌Project Overview
SmartLab Guardian is an embedded-based laboratory security and automation system developed with the LPC2148 ARM7 microcontroller. The main purpose of this project is to enhance laboratory security, automate electrical equipment control, minimize unnecessary power consumption, and improve safety during emergency situations. The system combines password authentication through a keypad, time-based scheduling using a Real-Time Clock (RTC), wireless control through an infrared remote, LCD-based monitoring, and external interrupt mechanisms into one integrated platform.

#  🎯Objectives
- To provide secure laboratory access through password verification.
- To automate equipment operation according to predefined laboratory working hours using RTC.
- To enable wireless equipment control using an IR-based TV remote.
- To display authentication information, system conditions, and alerts on an LCD.
- To implement external interrupts for RTC configuration and emergency shutdown.
- To improve laboratory safety, access management, and energy conservation.
 # Block Diagram
![Smart Lab Guardian Block Diagram](block.png)
#  🧰 Hardware Requirements
| Component | Purpose |
|-----------|---------|
| LPC2148 (ARM7) | Acts as the main controller of the system. |
| 16×2 LCD | Displays messages, time, and system information. |
| 4×4 Keypad | Used for password entry and user interaction. |
| RTC | Maintains real-time date and time for scheduling. |
| TSOP1738 | Detects incoming infrared signals. |
| TV Remote | Provides wireless equipment control. |
| LEDs | Indicates the operating condition of devices. |
| Buzzer | Generates sound alerts during emergency conditions. |
| Switches | Used for emergency operations and RTC settings. |
| Relay Drivers | Control the switching of connected equipment. |

#  💻 Software Requirements
- Embedded C programming language
- Keil µVision IDE
- Flash Magic
- LPC2148 microcontroller device support

#  🔌 Hardware Pin Connections

| Hardware Component | LPC2148 Pin | Description |
|--------------------|-------------|-------------|
| TSOP1738 IR Receiver | P0.28 | Receives infrared signals from the TV remote. |
| 4×4 Keypad | P1.16 – P1.23 | Accepts password and user inputs. |
| LCD Data Pins | P0.16 – P0.23 | Transfers commands and data to the LCD. |
| LCD RS | P0.8 | Selects the command or data register. |
| LCD EN | P0.9 | Controls the LCD enable operation. |
| Device 1 | P0.5 | Controls the first connected device. |
| Device 2 | P0.6 | Controls the second connected device. |
| Buzzer | P1.25 | Provides audio alerts during emergency conditions. |
| EINT0 | P0.1 | Used for RTC configuration. |
| EINT1 | P0.3 | Used for emergency shutdown. |

#  🏗️ Project Flow Chart
The LPC2148 microcontroller serves as the central processing unit, receiving inputs from the keypad, IR receiver, and external switches while controlling the LCD, LEDs, buzzer, and connected devices. The flowchart explains the complete sequence of operations, starting from password verification and continuing through RTC scheduling, remote control, and emergency handling.
![SmartLab Guardian Flowchart](flowchart.jpeg)
#  🔄 Working Principle

#  🔑 1. Password Authentication Using 4×4 Keypad
- The user enters the security password through the 4×4 matrix keypad connected to the LPC2148 microcontroller.
- The controller scans the keypad and collects the entered characters.
- The received password is checked against the predefined password stored in the program.
- If the entered password does not match, the LCD displays an incorrect-password message and allows the user to attempt authentication again.
- When the password is valid, the LCD displays a welcome or successful authentication message.
- After successful verification, the controller proceeds to check the laboratory working schedule using RTC.
  
# ⏰ 2. RTC-Based Laboratory Scheduling
- The Real-Time Clock maintains the current date and time required for laboratory access management.
- The LPC2148 retrieves the RTC values and compares the current time with the configured laboratory opening and closing times.
- When the current time is within the permitted working hours, the system allows laboratory operation and initializes the device status.
- If the current time is outside the specified working period, the LCD displays LAB TIME OVER – ACCESS DENIED, and laboratory access is restricted.
- The controller continuously checks the RTC information to ensure that equipment operates only during the configured schedule.
- This method helps automate laboratory timing and avoids unnecessary equipment operation outside working hours.
  
#  📡 3. IR Remote Control Using RC5 Protocol
- A standard television remote is used to send wireless commands for controlling the connected laboratory devices.
- The TSOP1738 infrared receiver detects the incoming IR signals, which are transmitted using approximately 38 kHz carrier modulation.
- The receiver provides the demodulated output signal to the LPC2148 microcontroller.
- The system follows the RC5 infrared communication protocol to identify and process the received commands.
- The RC5 communication format contains a 14-bit frame consisting of two start bits, one toggle bit, five address bits, and six command bits.
- The microcontroller decodes the received frame and identifies the corresponding command.
- Based on the decoded command, the controller performs the required ON/OFF operation on the connected devices.
- Unknown or invalid commands are ignored, and the system continues its normal monitoring process.
  
#  🔀 4. RC5 Manchester Encoding
- The RC5 communication protocol uses Manchester encoding, which is also called bi-phase encoding, to transmit binary information.
- In this encoding technique, each bit is divided into two equal time intervals.
- A signal transition takes place at the middle of every bit period.
- The direction of the transition determines whether the transmitted bit represents logic 0 or logic 1.
- In the commonly used RC5 convention, a high-to-low transition represents logic 1, whereas a low-to-high transition represents logic 0.
- This encoding method provides proper synchronization between the transmitter and receiver.
- The total bit duration in RC5 is approximately 1.778 ms, and each half-bit duration is around 889 µs.
- The LPC2148 identifies the signal transitions and their timing intervals to reconstruct the complete 14-bit RC5 frame.
- After decoding, the address and command fields are extracted to determine the required remote-control operation.
  
#  🖥️ 5. LCD and Status Indication
- The LCD acts as the primary display unit for presenting system information and user messages.
- It displays the project welcome message, password verification status, RTC date and time, laboratory access information, and device-control details.
- During password verification, it indicates whether the entered password is correct or incorrect.
- During RTC operation, it shows the current date, time, and laboratory access status.
- LEDs are used to visually represent the ON/OFF conditions of the connected equipment.
- The buzzer produces an audible warning during emergency operations to alert the user.
- These indication mechanisms make it easier to monitor the overall system operation.
  
# ⚡ 6. External Interrupt Handling
Two external interrupts, EINT0 and EINT1, are configured in the LPC2148 to perform important system operations.

* EINT0 – RTC Configuration
- EINT0 is configured to activate the RTC editing mode.
- Whenever this interrupt occurs, the LCD displays the RTC configuration menu.
- The administrator can change the laboratory opening time and closing time using the RTC editing function.
- After modifying the time boundaries, the controller retrieves the current RTC values.
- The current time is compared with the newly configured laboratory schedule.
- If the current time is within the permitted limits, laboratory access is allowed.
- Otherwise, the LCD displays LAB CLOSED, and the controller continues monitoring the RTC.
  
* EINT1 – Emergency Shutdown
- EINT1 is implemented to handle emergency conditions within the laboratory.
- When the emergency switch activates the interrupt, the LPC2148 immediately executes the programmed emergency response.
- Both Device 1 and Device 2 are switched OFF.
- The buzzer is turned ON to generate an emergency warning.
- The LCD displays the emergency message to indicate that the system has entered emergency mode.
- This mechanism provides a quick response during unexpected situations and helps improve laboratory safety.
  
#  🔁 7. Continuous Monitoring and Remote Operation
- The system continuously monitors the RTC values and checks for external interrupt conditions.
- When EINT0 is activated, the controller enters RTC configuration mode.
- When EINT1 is triggered, the emergency shutdown procedure is executed.
- If no external interrupt is detected, the controller checks for incoming commands from the IR remote.
- When a valid RC5 command is received, the corresponding device operation is performed.
- If no valid command is available, the system continues its normal RTC monitoring operation.
- This continuous monitoring process combines scheduled access, wireless equipment control, RTC modification, and emergency protection within a single embedded platform.
# Project output
# 1. Password Fail
<img src="password.jpeg" width="500">
# 2. Password success
<img src="password%20success.jpeg" width="500">
# 3. Welcome to lab
<img src="welcome%20to%20lab.jpeg" width="500">
# 4. Access approved
<img src="access.jpeg" width="500">
# 5.Live RTC
<img src="rtc%20live.jpeg" width="500">
# 6.Lab access
<img src="lab%20access.jpeg" width="500">
# 7.Emergency
<img src="emergency.jpeg" width="500">
# 8.RTC
<img src="rtc%20edit.jpeg" width="500">

<img src="rtc%20edit%201.jpeg" width="500">

<img src="rtc%20edit2.jpeg" width="500">
# 9.RTC Start Time
<img src="start%20hr.jpeg" width="500">

<img src="start%20min.jpeg" width="500">

<img src="start%20sec.jpeg" width="500">
# 10.RTC End Time
<img src="end%20hr.jpeg" width="500">

<img src="end%20min.jpeg" width="500">

<img src="end%20sec.jpeg" width="500">
# 11. Devices
<img src="device.jpeg" width="500">

<img src="device1.jpeg" width="500">

<img src="device2.jpeg" width="500">

# ✨ Key Features
- Secure laboratory entry using password authentication.
- Automatic laboratory scheduling through RTC.
- Wireless equipment operation using an IR remote.
- Real-time information display through LCD.
- Visual status indication using LEDs.
- Emergency warning through buzzer.
- Interrupt-controlled emergency shutdown.
- RTC time configuration using an external interrupt.
- Centralized monitoring and management of laboratory equipment.

#  🚀 Applications
1. Educational Laboratories: Helps control laboratory entry, manage working hours, and operate electrical equipment securely.
2. Engineering and Research Laboratories: Supports automated equipment operation, scheduled access, and emergency protection.
3. Industrial Training Centers: Provides controlled equipment usage and time-based access management for training environments.
4. Equipment Testing Facilities: Enables wireless device control and prevents equipment operation outside predefined working hours.
5. Smart Campus Automation: Can be extended as part of an automated laboratory management system in educational institutions.
6. Restricted Access Areas: Provides password verification and scheduled access control for locations where equipment usage must be monitored.
7. Safety-Based Automation Systems: Demonstrates emergency interrupt handling, audio alerts, and automatic equipment shutdown.

#  🔮  Future Enhancements
- Wi-Fi or GSM Integration: Add wireless connectivity for remote monitoring and control of laboratory equipment.
- RFID or Fingerprint Authentication: Improve security by introducing advanced user identification methods.
- Sensor Integration: Include smoke, gas leakage, and temperature sensors for additional safety monitoring.
- Cloud-Based Monitoring: Store equipment status and system activity information on cloud platforms.
- Mobile Application: Develop a dedicated application to monitor and manage laboratory operations remotely.

#  🎓 Conclusion
SmartLab Guardian provides an integrated solution for improving laboratory security, automation, and equipment management using the LPC2148 ARM7 microcontroller. The project combines password-based authentication, RTC scheduling, infrared remote control, LCD monitoring, and interrupt-based emergency operations into a single embedded system. The 4×4 keypad provides secure user authentication, while the RTC module manages laboratory access according to predefined working hours. The TSOP1738 infrared receiver enables wireless equipment operation through a standard TV remote using the RC5 communication protocol and Manchester encoding technique. The LCD provides important system information, including authentication results, current date and time, laboratory access conditions, and equipment status. LEDs and the buzzer provide additional visual and audio indications to the user. Furthermore, the implementation of EINT0 and EINT1 improves the functionality of the system by providing RTC configuration and emergency shutdown operations. These interrupt mechanisms allow the controller to respond to important events and execute the required operations.
Overall, this project demonstrates the practical implementation of ARM7 microcontroller programming, Embedded C, GPIO interfacing, RTC operations, infrared communication, LCD interfacing, and external interrupts. It highlights how embedded technology can be used to develop secure, automated, and energy-efficient laboratory environments.

#  👩‍💻 Technologies Used
Embedded C ARM7 LPC2148 RTC IR Communication TSOP1738-RC5 Protocol UART 
LCD Interfacing External Interrupts
*Project:* SmartLab Guardian – Secure and Automated Laboratory Control System

*Domain:* Embedded Systems

*Controller:* LPC2148 ARM7
