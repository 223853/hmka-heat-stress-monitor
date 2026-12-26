
# IoT-Based Heat Stress Monitoring System for Engineering Students during Outdoor Activities

**Course:** ECC3313 - Embedded Systems Design (Semester 1, 2026/2027)  
**Institution:** Department of Computer and Communication Systems Engineering, Faculty of Engineering, Universiti Putra Malaysia (UPM)  
**Lecturer:** Dr. Faisul Arif Bin Ahmad  
**Group:** HMKA  

## Current Status
> **Phase:** Preliminary design & firmware skeleton complete; physical assembly pending.

## Team Members
| Name | Matric No. | Role |
| :--- | :--- | :--- |
| Muhammad Faris Hakimi Bin Mohd Hafiz | 224974 | Project Coordinator & Progress Tracking |
| Abdirahman Mohamed Hassan | 218335 | Research, Standards Alignment & Completion Planning |
| Kugganaathan A/L Loganathan | 223619 | System Design, Hardware Architecture & Circuit Schematics |
| Muhammad Asraff Ambia Bin Adlishah | 223853 | Coding, Sensor Calibration, Subsystem Testing & Version Control |

## Hardware Components
* **Microcontroller:** Arduino UNO R4 WiFi (with built-in 12×8 LED Matrix and Wi-Fi)
* **Environmental Sensor:** DHT22 (Temperature & Relative Humidity)
* **Physiological Sensor:** MAX30102 (Optical Heart Rate & SpO2)
* **Local Audio Alert:** Piezo Buzzer
* **Remote Alerts:** Telegram Bot (every 5000 ms interval when triggered)

## System Overview
The system measures ambient temperature and relative humidity with the DHT22, computes the Heat Index using the Steadman and Rothfusz formulas, and pairs it with heart rate and SpO2 readings from the MAX30102. It classifies heat-stress risk into four levels (`0: Safe`, `1: Caution`, `2: Danger`, `3: Critical`), displaying status on the built-in 12×8 LED matrix, sounding the piezo buzzer, and sending Telegram alerts when thresholds are exceeded.

## Repository Contents
* `README.md` — Project documentation and current status
* `heat_stress_wip.ino` — Work-in-progress Arduino firmware skeleton (upcoming)
