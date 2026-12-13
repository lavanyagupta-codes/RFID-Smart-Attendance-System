# RFID-Based Smart Attendance Management System

An automated attendance management system built using Arduino Uno, RC522 RFID reader, Python, and Google Sheets.

## Project Overview
This project automates attendance tracking using RFID-based identification. When a registered RFID card is scanned, the system identifies the user and records attendance digitally.


## System Architecture

```mermaid
flowchart TD
    A[RFID Card] --> B[RC522 RFID Reader]
    B --> C[Arduino Uno]
    C -->|USB Serial Communication| D[Python Script]
    D --> E[Google Sheets]
    C --> F[16x2 I2C LCD Display]
```


## Technologies Used
- Arduino Uno
- RC522 RFID Reader
- Python
- Arduino C/C++
- Google Sheets
- I2C LCD Display (16x2)

## Features
- Contactless RFID-based identification
- Automated attendance recording
- Real-time LCD feedback
- Digital attendance storage using Google Sheets
- Hardware and software integration

## Hardware Configuration
- Arduino Uno
- RC522 RFID module
- 16x2 I2C LCD Display
- RFID Cards

## How It Works
1. A user scans their RFID card.
2. The RC522 reader reads the card identifier.
3. Arduino processes the RFID input.
4. Python handles attendance data.
5. Attendance is recorded in Google Sheets.
6. The LCD displays the attendance status.

## Future Improvements
- Attendance analytics dashboard
- Improved duplicate-entry management
- User management interface
- Attendance report generation
## Project Gallery

### LCD Display
![LCD Display](lcd-display.jpeg)

### Hardware Setup
![Hardware Setup](Hardware-setup.jpeg)

### Attendance Records
![Attendance Records](Attendance-records-RFID attendance system.jpeg)

## Developer
**Lavanya Gupta**  
BCA Student | Aspiring Software Engineer
