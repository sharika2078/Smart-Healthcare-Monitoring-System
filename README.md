# Smart Health Monitoring System using LPC2129

An embedded health-monitoring prototype designed to measure body temperature, pulse rate and oxygen saturation (SpO₂) using sensor-based data acquisition and processing.

## Project Overview

This project integrates the *LPC2129 microcontroller* with the LM35 temperature sensor and MAX30102 pulse oximeter to monitor essential health parameters. The measured values are displayed on an LCD and UART serial terminal. LEDs and a buzzer provide status indications based on programmed conditions.

## Hardware Components

| Component | Purpose |
|---|---|
| LPC2129 | Main microcontroller |
| LM35 | Temperature measurement |
| MAX30102 | Pulse rate and SpO₂ measurement |
| LCD | Displays measured parameters |
| LEDs | Visual status indication |
| Buzzer | Audio indication |

## Software and Tools

- Programming Language: Embedded C
- IDE: Keil µVision
- Microcontroller: LPC2129
- Communication Interfaces: ADC, I²C, UART and GPIO

## Working Principle

1. The LPC2129 initializes the sensors and required peripherals.
2. The LM35 provides temperature data through the ADC.
3. The MAX30102 supplies Red and IR samples for pulse-rate and SpO₂ calculation.
4. The system checks finger presence before performing pulse-oximeter calculations.
5. Processed measurements are displayed on the LCD and UART terminal.
6. LEDs and buzzer respond according to programmed threshold conditions.

## Repository Structure

text
Smart-Health-Monitoring-System-LPC2129/
│
├── Source_Code/
│   └── Embedded_C_Files
│
├── Documentation/
│   └── Project_Report.pdf
│
│
└── README.md


## Key Features

- Multi-parameter health monitoring.
- Temperature measurement using LM35.
- Pulse-rate and SpO₂ estimation using MAX30102.
- LCD and serial-terminal output.
- LED and buzzer-based status indication.
- Modular Embedded C implementation.

## Future Enhancements

- Improved signal filtering and calibration.
- Long-term measurement data logging.
- Wireless monitoring capabilities.
- Compact and portable hardware design.

## Note

This project is developed for educational purposes and is not intended to replace certified medical equipment or professional medical diagnosis.
