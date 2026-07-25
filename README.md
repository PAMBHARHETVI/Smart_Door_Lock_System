# 🔐 ESP32 Smart Door Lock System

An IoT-based Smart Door Lock System developed using ESP32 that provides secure web-based authentication through Google Sheets and controls a physical door lock using a servo motor. The system also displays real-time status on an I2C LCD.

---

## 📌 Project Overview

This project demonstrates how an ESP32 can be used as a standalone smart door lock server. Users connect to the ESP32 through WiFi, enter their login credentials on a web page, and the ESP32 verifies them using Google Sheets before unlocking the door.

After successful authentication:

- The door unlocks automatically.
- The LCD displays the logged-in user's name.
- After 10 seconds, the door locks again automatically.

If authentication fails, an error message is displayed on the login page and LCD.

---

## 🚀 Features

- 🔐 Secure Login System
- 🌐 Web-based User Interface
- ☁️ Google Sheets Authentication
- 📶 WiFi AP + STA Mode
- 🔓 Servo Motor Door Lock Control
- 📟 16x2 I2C LCD Status Display
- ⏱ Automatic Door Relocking
- ❌ Invalid Login Detection

---

## 🛠 Hardware Used

- ESP32 Development Board
- Servo Motor
- 16x2 I2C LCD Display
- Jumper Wires
- Breadboard
- USB Cable

---

## 💻 Software Used

- Arduino IDE
- ESP32 Board Package
- Google Apps Script
- Google Sheets

Libraries:

- WiFi.h
- HTTPClient.h
- ESP32Servo.h
- Wire.h
- LiquidCrystal_I2C.h

---

## ⚙️ System Workflow

1. ESP32 starts in AP + STA mode.
2. User connects to the ESP32 WiFi.
3. User opens the login webpage.
4. Username and password are entered.
5. ESP32 sends credentials to Google Apps Script.
6. Google Sheets verifies the credentials.
7. If valid:
   - Servo unlocks the door.
   - LCD displays the user's name.
   - Door locks automatically after 10 seconds.
8. If invalid:
   - Login is rejected.
   - LCD displays "Login Failed".
   - Error message appears on the webpage.

---

## 📡 WiFi Configuration

### Station Mode (Internet)

ESP32 connects to a mobile hotspot for internet access.

### Access Point Mode

ESP32 creates its own WiFi network.

Example:

SSID: ESP32_Door

Password: 12345678

---


## 🔮 Future Improvements

- RFID Authentication
- Fingerprint Sensor
- Face Recognition
- Mobile App Integration
- OTP Verification
- Email Notifications
- Activity Logs
- Firebase Database Support

---

## 🎯 Applications

- Smart Homes
- Offices
- Laboratories
- College Projects
- IoT Learning
- Access Control Systems

---

 
## 👥 Team Members

- HetviPambhar - https://github.com/PAMBHARHETVI
- Dimpal Nakum - https://github.com/Dimpal-1105
- Helly Parmar - https://github.com/Helly-Parmar

---

## ⭐ If you like this project

Please consider giving this repository a ⭐ on GitHub.