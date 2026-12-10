# SecureVote – Smart Electronic Voting Machine with Tamper Detection

## Project Overview
SecureVote is an RFID-based smart electronic voting machine designed to provide secure and authorized voting. The system uses RFID authentication to identify eligible voters and includes tamper detection to improve voting security.

## Objective
- Provide secure voter authentication using RFID cards.
- Prevent unauthorized voting.
- Detect tampering attempts.
- Display voting information through an LCD.
- Control the voting mechanism using a servo motor.

## Technologies Used
- Embedded C / C++
- Arduino IDE
- ESP32
- Wokwi Simulator

## Hardware Components
- ESP32 Development Board
- MFRC522 RFID Reader
- RFID Cards
- 16×2 LCD Display
- Servo Motor
- Push Buttons
- Buzzer
- Green LED
- Red LED
- Tamper Detection Switch

## Working Principle
1. The system starts and displays the voting machine ready message on the LCD.
2. The voter scans an RFID card.
3. The ESP32 checks whether the RFID card is authorized.
4. Authorized voters can proceed with the voting process.
5. Push buttons are used for candidate selection.
6. The servo motor controls the voting mechanism.
7. The tamper detection switch helps identify unauthorized physical interference.
8. The LCD displays the system status.

## Key Features
- RFID-based voter authentication
- Tamper detection mechanism
- LCD status display
- Servo motor-based control
- Buzzer and LED indications
- Embedded voting system prototype

## Applications
- Electronic voting prototypes
- College-level voting demonstrations
- Secure access-controlled voting systems

## Future Enhancements
- Encrypted vote storage
- Real-time voting result dashboard
- Biometric voter verification
- Privacy-preserving ballot randomization
- Secure wireless result transmission

## Project Status
Prototype developed and tested using the Wokwi simulation platform.

## Author
Divya Roshna RJ

**Domain:** Embedded Systems | IoT | Electronics and Communication Engineering
