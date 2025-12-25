# 🚂 Intelligent Passenger Authentication & Service Facilitation Framework

<div align="center">

![ESP32-CAM](https://img.shields.io/badge/ESP32--CAM-Platform-blue)
![Arduino](https://img.shields.io/badge/Arduino-Framework-green)
![License](https://img.shields.io/badge/License-MIT-yellow)

**AI-driven Intelligent Passenger Authentication & Service Facilitation Framework** that combines QR code authentication, Google Sheets integration, and SMS notifications to provide seamless passenger services in transportation systems.

[Features](#-features) • [Hardware](#-hardware-requirements) • [Installation](#-installation) • [Configuration](#-configuration) • [Usage](#-usage)

</div>

---

## 📋 Table of Contents

- [Overview](#-overview)
- [Features](#-features)
- [Hardware Requirements](#-hardware-requirements)
- [Software Requirements](#-software-requirements)
- [Installation](#-installation)
- [Configuration](#-configuration)
- [Pin Connections](#-pin-connections)
- [How It Works](#-how-it-works)
- [Usage Guide](#-usage-guide)
- [Google Sheets Setup](#-google-sheets-setup)
- [Project Structure](#-project-structure)
- [Troubleshooting](#-troubleshooting)
- [Contributing](#-contributing)
- [License](#-license)

---

## 🎯 Overview

This project implements an intelligent passenger authentication and service facilitation system using ESP32-CAM. The system enables:

- **QR Code Authentication**: Passengers scan QR codes for seat confirmation
- **Service Requests**: Multiple service types (Pantry, Medical, Police, Customer Care)
- **Data Logging**: Automatic logging to Google Sheets
- **SMS Notifications**: Real-time SMS alerts via GSM module
- **LCD Display**: User-friendly interface with I2C LCD
- **Button Interface**: Three-button control system for service selection

---

## ✨ Features

### 🔐 Authentication Features
- ✅ QR Code scanning for passenger authentication
- ✅ Seat confirmation system
- ✅ Real-time validation and processing

### 📱 Service Facilitation
- 🍽️ **Pantry Service**: Request food and beverages
- 🏥 **Medical Service**: Emergency medical assistance
- 🚔 **Police Service**: Security and safety requests
- 💬 **Customer Care**: General assistance and support

### 📊 Data Management
- 📈 Automatic Google Sheets integration
- 📝 Real-time data logging
- 🔄 Synchronized data updates

### 📲 Communication
- 📧 SMS notifications via GSM module (SIM900A)
- 🌐 WiFi connectivity for cloud services
- 📺 LCD display for user feedback

### 🎛️ User Interface
- 🖥️ 20x4 I2C LCD display
- 🔘 Three-button control system
- 💡 LED indicators for status

---

## 🔧 Hardware Requirements

### Main Components
| Component | Quantity | Description |
|-----------|----------|-------------|
| **ESP32-CAM** | 1 | Main microcontroller with camera |
| **SIM900A GSM Module** | 1 | SMS communication |
| **I2C LCD Display** | 1 | 20x4 character display |
| **Relay Module** | 1 | Door control (optional) |
| **Push Buttons** | 3 | User input controls |
| **Resistors** | 3 | Pull-up resistors for buttons |
| **Jumper Wires** | - | Connections |
| **Breadboard** | 1 | Prototyping (optional) |
| **Power Supply** | 1 | 5V/3A for ESP32-CAM |

### Additional Components
- SIM Card (with active SMS plan)
- Micro USB cable for programming
- WiFi router/access point

---

## 💻 Software Requirements

### Development Environment
- **Arduino IDE** (v1.8.19 or later) or **PlatformIO**
- **ESP32 Board Support** for Arduino IDE
- **Required Libraries** (see Installation section)

### Required Libraries
```
- ESP32 Board Package
- ESP32QRCodeReader
- LiquidCrystal_I2C
- WiFi (built-in)
- HTTPClient (built-in)
- Wire (built-in)
```

---

## 📦 Installation

### Step 1: Install Arduino IDE
1. Download Arduino IDE from [arduino.cc](https://www.arduino.cc/en/software)
2. Install the IDE on your computer

### Step 2: Add ESP32 Board Support
1. Open Arduino IDE
2. Go to **File → Preferences**
3. Add this URL to **Additional Board Manager URLs**:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
4. Go to **Tools → Board → Boards Manager**
5. Search for "ESP32" and install **esp32 by Espressif Systems**

### Step 3: Install Required Libraries
1. Go to **Sketch → Include Library → Manage Libraries**
2. Install the following libraries:
   - **ESP32QRCodeReader** by me-no-dev
   - **LiquidCrystal_I2C** by Frank de Brabander

### Step 4: Clone/Download Repository
```bash
git clone https://github.com/vedntb/Intelligent-Passenger-Authentication-and-Service-Facilitation-Framework-.git
cd Intelligent-Passenger-Authentication-and-Service-Facilitation-Framework-
```

### Step 5: Open and Upload Code
1. Open `arduino.cpp` in Arduino IDE
2. Select board: **Tools → Board → ESP32 Arduino → AI Thinker ESP32-CAM**
3. Select port: **Tools → Port → [Your COM Port]**
4. Click **Upload** button

---

## ⚙️ Configuration

### WiFi Configuration
Edit these lines in `arduino.cpp`:
```cpp
const char* ssid = "YOUR_WIFI_SSID";        // Your WiFi network name
const char* password = "YOUR_WIFI_PASSWORD"; // Your WiFi password
```

### Google Sheets Configuration
1. Create a Google Apps Script (see [Google Sheets Setup](#-google-sheets-setup))
2. Get your Script ID
3. Update this line:
```cpp
String GAS_ID = "YOUR_GOOGLE_APPS_SCRIPT_ID";
```

### GSM Module Configuration
Update the phone number for SMS notifications:
```cpp
sim900.println("AT+CMGS=\"+919764272225\""); // Replace with your number
```

### LCD Configuration
If using a different I2C address, update:
```cpp
LiquidCrystal_I2C lcd_i2c(0x27, total_columnas, total_lineas);
// Common addresses: 0x27 or 0x3F
```

---

## 🔌 Pin Connections

### ESP32-CAM Pinout

| Component | ESP32-CAM Pin | Description |
|-----------|---------------|-------------|
| **LCD SDA** | GPIO 14 | I2C Data Line |
| **LCD SCL** | GPIO 15 | I2C Clock Line |
| **Button 1** | GPIO 12 | Help/Service Button |
| **Button 2** | GPIO 13 | Service Selection |
| **Button 3** | GPIO 2 | Send Request |
| **LED Flash** | GPIO 4 | Status Indicator |
| **Relay (Door)** | GPIO 12 | Door Control |
| **GSM RX** | GPIO 3 | SIM900A TX |
| **GSM TX** | GPIO 1 | SIM900A RX |

### Power Connections
- **ESP32-CAM**: 5V via USB or external power
- **LCD**: 5V (can share with ESP32)
- **GSM Module**: 5V (may need separate power supply)
- **Common GND**: Connect all GND together

### Wiring Diagram
```
ESP32-CAM          I2C LCD
GPIO 14 (SDA)  →   SDA
GPIO 15 (SCL)  →   SCL
5V            →    VCC
GND           →    GND

ESP32-CAM          SIM900A
GPIO 3 (RX)    →   TX
GPIO 1 (TX)    →   RX
GND            →   GND
5V             →   VCC (if compatible)
```

---

## 🔄 How It Works

### System Flow

```
┌─────────────────┐
│  Passenger      │
│  Scans QR Code  │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│  ESP32-CAM      │
│  Reads QR Data  │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│  Display on LCD │
│  "Seat Confirm" │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│  User Selects   │
│  Service Type   │
│  (Button 2)     │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│  Send Request   │
│  (Button 3)     │
└────────┬────────┘
         │
         ├─────────────────┐
         │                 │
         ▼                 ▼
┌──────────────┐  ┌──────────────┐
│ Google Sheets│  │  SMS Alert   │
│   Log Data   │  │   Send SMS   │
└──────────────┘  └──────────────┘
```

### Key Functions

1. **QR Scanner**: Continuously scans for QR codes using ESP32-CAM
2. **Authentication**: Validates QR code and displays seat confirmation
3. **Service Selection**: Button 2 cycles through service types
4. **Request Submission**: Button 3 sends request and triggers SMS
5. **Data Logging**: All events logged to Google Sheets
6. **SMS Notification**: Alert sent via GSM module

---

## 📖 Usage Guide

### For Passengers

1. **Scan QR Code**
   - Present your QR code ticket to the camera
   - Wait for "Seat Conform" message on LCD

2. **Request Service**
   - Press **Button 2** to cycle through services:
     - Pantry
     - Medical
     - Police
     - Customer Care
   - Press **Button 3** to send request
   - Confirmation SMS will be sent

3. **Get Help**
   - Press **Button 1** for general help
   - Information displayed on LCD

### For Administrators

- Monitor Google Sheets for real-time passenger requests
- Receive SMS notifications for service requests
- Track authentication events and service usage

---

## 📊 Google Sheets Setup

### Step 1: Create Google Sheet
1. Go to [Google Sheets](https://sheets.google.com)
2. Create a new spreadsheet
3. Name columns: **Timestamp**, **Service Type**, **QR Data**

### Step 2: Create Apps Script
1. Go to **Extensions → Apps Script**
2. Paste this code:

```javascript
function doGet(e) {
  var sheet = SpreadsheetApp.getActiveSpreadsheet().getActiveSheet();
  var timestamp = new Date();
  var serviceType = e.parameter.value1 || "Unknown";
  var qrData = e.parameter.value2 || "No Data";
  
  sheet.appendRow([timestamp, serviceType, qrData]);
  
  return ContentService.createTextOutput(JSON.stringify({
    "state": "success",
    "message": "Data logged successfully"
  })).setMimeType(ContentService.MimeType.JSON);
}
```

### Step 3: Deploy as Web App
1. Click **Deploy → New Deployment**
2. Select type: **Web app**
3. Execute as: **Me**
4. Who has access: **Anyone**
5. Click **Deploy**
6. Copy the **Web App URL**
7. Extract the Script ID from the URL:
   ```
   https://script.google.com/macros/s/[SCRIPT_ID]/exec
   ```

### Step 4: Update Code
Replace `GAS_ID` in `arduino.cpp` with your Script ID.

---

## 📁 Project Structure

```
Intelligent-Passenger-Authentication-and-Service-Facilitation-Framework-/
│
├── arduino.cpp              # Main ESP32 code
├── README.md                # This file
├── FINAL_THESIS.pdf         # Project thesis document
├── Technical_README.pdf      # Technical documentation
├── Structure.jpeg            # System architecture diagram
├── Hardware.jpeg             # Hardware setup images
└── Poster.jpeg              # Project poster
```

### Code Structure

```cpp
// Main Functions
void setup()              // Initialization
void loop()               // Main program loop

// QR Code Functions
void QR_scanner()         // Scan and process QR codes

// Button Functions
void button_scan()        // Read button inputs
void key_process1()       // Button 1 handler (Help)
void key_process2()       // Button 2 handler (Service selection)
void key_process3()       // Button 3 handler (Send request)

// Display Functions
void home_message()       // Reset to home screen
void disp_delay()         // Display delay handler

// Data Functions
void storemsg()           // Store and process QR data
void write_google_sheet() // Send data to Google Sheets

// Communication Functions
void send_sms()           // Send SMS via GSM
void sendCommand()        // GSM command handler

// Control Functions
void openDoor()           // Open door relay
void closeDoor()          // Close door relay
```

---

## 🔍 Troubleshooting

### Common Issues

#### QR Code Not Scanning
- **Problem**: Camera not detecting QR codes
- **Solution**: 
  - Ensure good lighting
  - Check camera focus
  - Verify QR code is clear and readable
  - Increase delay in `QR_scanner()` function

#### WiFi Connection Failed
- **Problem**: ESP32 not connecting to WiFi
- **Solution**:
  - Verify SSID and password are correct
  - Check WiFi signal strength
  - Ensure 2.4GHz network (ESP32 doesn't support 5GHz)
  - Check Serial Monitor for error messages

#### LCD Not Displaying
- **Problem**: Blank or garbled LCD
- **Solution**:
  - Verify I2C address (try 0x27 or 0x3F)
  - Check SDA/SCL connections
  - Verify power supply (5V)
  - Use I2C scanner to find correct address

#### SMS Not Sending
- **Problem**: GSM module not sending SMS
- **Solution**:
  - Verify SIM card is inserted and active
  - Check GSM module power supply (may need 5V/2A)
  - Verify RX/TX connections are correct
  - Check phone number format (include country code)
  - Test with AT commands in Serial Monitor

#### Google Sheets Not Updating
- **Problem**: Data not appearing in spreadsheet
- **Solution**:
  - Verify Script ID is correct
  - Check Apps Script deployment settings
  - Ensure web app is deployed (not just saved)
  - Check Serial Monitor for connection errors
  - Verify WiFi connection is active

### Serial Monitor Debugging
Enable Serial Monitor (115200 baud) to see debug messages:
- WiFi connection status
- QR code scan results
- Google Sheets connection status
- SMS sending status
- Button press events

---

## 🤝 Contributing

Contributions are welcome! Please follow these steps:

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

### Contribution Guidelines
- Follow existing code style
- Add comments for complex logic
- Test thoroughly before submitting
- Update documentation as needed

---

## 📄 License

This project is licensed under the MIT License - see the LICENSE file for details.

---

## 👥 Authors

- **Vedant** - [GitHub Profile](https://github.com/vedntb)

---

## 🙏 Acknowledgments

- ESP32 community for excellent documentation
- Arduino community for libraries and support
- Google Apps Script for cloud integration
- All contributors and testers

---

## 📞 Support

For support, please:
- Open an issue on GitHub
- Check existing issues for solutions
- Review the troubleshooting section

---

## 🔮 Future Enhancements

- [ ] Multi-language support
- [ ] Voice announcements
- [ ] Mobile app integration
- [ ] Advanced analytics dashboard
- [ ] Biometric authentication
- [ ] Cloud database integration
- [ ] Real-time notifications
- [ ] Admin web portal

---

<div align="center">

**⭐ If you find this project useful, please give it a star! ⭐**

Made with ❤️ for intelligent transportation systems

</div>
