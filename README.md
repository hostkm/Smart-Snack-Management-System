# 🍫 Smart Snack Management System (SSMS)

### An IoT-Based Smart Vending Machine Using Edge–Fog–Cloud Architecture

<div align="center">

**EEX5346 – Embedded Systems Design Project 2025**

![Status](https://img.shields.io/badge/Status-Active-success?style=for-the-badge)
![Course](https://img.shields.io/badge/Course-EEX5346-orange?style=for-the-badge)
![Year](https://img.shields.io/badge/Year-2025-green?style=for-the-badge)
![Platform](https://img.shields.io/badge/Platform-IoT-blue?style=for-the-badge)

</div>

---

## 🌟 Overview

The **Smart Snack Management System (SSMS)** is an innovative IoT-enabled smart vending solution built using an **Edge–Fog–Cloud architecture**. It enables real-time monitoring, personalized snack recommendations, and provides a comprehensive web-based dashboard for operators.

### 🎯 Key Features

- 🌡️ Real-time machine environment monitoring (DHT11)
- 👤 User/Guest mode operation
- ☁️ Cloud-hosted personalized snack recommendations
- 🌫️ Fog gateway request forwarding
- 📊 Live dashboard with temperature monitoring and warnings
- 💡 Edge-based simulated LED feedback

**This system is designed as part of the EEX5346 Embedded Systems Design Project (OUSL).**

---

## 🏗️ Architecture Overview

```
┌─────────────────┐
│  ESP32 (Edge)   │
│  - DHT11 Sensor │
│  - LED Control  │
└────────┬────────┘
         │ WebSocket/HTTP
         ↓
┌─────────────────┐
│ Flask (Fog)     │
│ - API Gateway   │
│ - Forwarding    │
└────────┬────────┘
         │ REST/JSON
         ↓
┌─────────────────┐
│ Django (Cloud)  │
│ - User Auth     │
│ - ML Recommend. │
│ - Dashboard     │
└─────────────────┘
```

### ⚡ Layer Responsibilities

<table>
<tr>
<td width="33%" valign="top">

**🔷 Edge Layer**
- Temperature sensing
- Menu display
- JSON payload transmission
- Response parsing
- LED simulation

</td>
<td width="33%" valign="top">

**🔶 Fog Layer**
- API gateway
- Request forwarding
- Error handling
- Load balancing
- Data preprocessing

</td>
<td width="33%" valign="top">

**🔵 Cloud Layer**
- User validation (IDs: X, Y, Z)
- Trend analysis
- Personalized recommendations
- Dashboard rendering
- Data persistence

</td>
</tr>
</table>

---

## 📂 Repository Structure

```
SSMS/
│
├── 📁 FIRMWARE/
│   └── SSMS_FIRMWARE.ino
│
├── 📁 FLASK/
│   └── app.py
│
└── 📁 DJANGO/
    ├── manage.py
    ├── 📁 items/
    │   ├── views.py
    │   ├── models.py
    │   ├── urls.py
    │   ├── 📁 templates/items/
    │   │   └── dashboard.html
    │   └── 📁 migrations/
    └── 📁 DJANGO/
        ├── settings.py
        ├── urls.py
        └── wsgi.py
```

---

## 🧰 Hardware Requirements

| Component | Purpose | Specifications |
|-----------|---------|----------------|
| 🔌 **ESP32 DevKit V1** | Edge computation | WiFi 2.4GHz, Dual-core |
| 🌡️ **DHT11 Sensor** | Temperature & humidity monitoring | 0-50°C range |
| 💡 **LED Indicators** | Snack selection simulation | RGB/Standard LEDs |
| 🔌 **USB Cable** | Flashing ESP32 | Micro-USB/USB-C |
| 📡 **2.4GHz WiFi Network** | Communication layer | 802.11 b/g/n |

---

## 💻 Software Requirements

### Programming Languages & Frameworks

- 🐍 **Python 3.8+**
- ⚙️ **Arduino IDE**
- 📡 **ESP32 Board Support**

### Required Python Packages

```bash
pip install flask requests django
```

**Package List:**
- `flask` - Fog layer API gateway
- `requests` - HTTP communication
- `django` - Cloud layer framework

---

## 🚀 Installation & Setup

### **1️⃣ Start the Cloud Layer (Django)**

```bash
cd DJANGO
pip install django
python manage.py migrate
python manage.py runserver 127.0.0.1:8000
```

✅ Django now runs at: **http://127.0.0.1:8000**

---

### **2️⃣ Start the Fog Layer (Flask)**

```bash
cd FLASK
pip install flask requests
python app.py
```

✅ Flask runs at: **http://0.0.0.0:5000**

---

### **3️⃣ Upload Firmware to ESP32**

#### Prerequisites

1. Open **Arduino IDE**
2. Install required libraries:
   - ESP32 board support
   - WiFi library (built-in)
   - HTTPClient (built-in)
   - ArduinoJson

#### Configuration

Open `SSMS_FIRMWARE.ino` and update:

```cpp
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
const char* flaskURL = "http://YOUR_PC_IP:5000/process";
```

#### Upload

1. Select **ESP32 Dev Module** from Tools → Board
2. Select correct **COM Port**
3. Click **Upload** ⬆️
4. Open **Serial Monitor** at **115200 baud**

---

## 🔧 Troubleshooting

### ❌ ESP32 Issues

<details>
<summary><b>🔴 ESP32 stuck on "......" during WiFi connection</b></summary>

**Causes:**
- Incorrect WiFi SSID/password
- ESP32 cannot connect to 5GHz networks
- Router out of range

**Solutions:**
- ✅ Verify WiFi credentials
- ✅ Check router band settings (use 2.4GHz)
- ✅ Move ESP32 closer to router
</details>

<details>
<summary><b>🟠 Server error on ESP32</b></summary>

**Causes:**
- Flask URL incorrect
- Flask server not running
- JSON payload malformed

**Solutions:**
- ✅ Verify Flask IP address and port
- ✅ Ensure Flask is running: `python app.py`
- ✅ Check Serial Monitor for error messages
</details>

---

### ❌ Dashboard Issues

<details>
<summary><b>🟡 Dashboard always shows 0°C</b></summary>

**Cause:**
- ESP32 has not sent any request yet

**Solution:**
- ✅ Verify ESP32 is connected and sending data
- ✅ Check Flask logs for incoming requests
- ✅ Refresh dashboard after ESP32 sends data
</details>

<details>
<summary><b>🟢 Django 404 Error - Missing /check_user route</b></summary>

**Cause:**
- URL configuration incomplete

**Solution:**
- ✅ Verify `urls.py` in Django app
- ✅ Ensure all routes are properly registered
- ✅ Run migrations: `python manage.py migrate`
</details>

---

## 📊 System Workflow

```mermaid
graph TD
    A[User Approaches Vending Machine] --> B[ESP32 Reads Temperature]
    B --> C{User Mode?}
    C -->|Guest| D[Display Standard Menu]
    C -->|Registered User| E[Send Request to Flask]
    E --> F[Flask Forwards to Django]
    F --> G[Django Validates User]
    G --> H[Generate Personalized Recommendations]
    H --> I[Send Response via Flask]
    I --> J[ESP32 Displays Recommendations]
    J --> K[User Selects Snack]
    K --> L[LED Simulation Activates]
    D --> K
```

---

## 📈 Future Enhancements

- 🔐 Enhanced user authentication system
- 📱 Mobile app integration
- 💳 Payment gateway integration
- 🤖 Advanced ML recommendation algorithms
- 📊 Analytics and reporting dashboard
- 🔔 Real-time inventory alerts
- 🌐 Multi-machine network support

---

## 📜 License

This project is licensed under the **MIT License**.

```
MIT License

Copyright (c) 2025 R.M.K.M Karunarathna

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.
```

---

## 🙋 Author

<div align="center">

### **R.M.K.M Karunarathna**

**B.Sc. Computer Engineering**  
The Open University of Sri Lanka (OUSL)

📧 Email: [kasunmahela2020.am@gmail.com](mailto:contact@example.com)  
🔗 LinkedIn: [linkedin.com/in/yourprofile](https://linkedin.com/in/yourprofile)  
💻 GitHub: [@hostkm](https://github.com/yourusername)

**© 2025 All Rights Reserved**

</div>

---

<div align="center">

### ⭐ If you find this project useful, please consider giving it a star!

**Made with ❤️ for IoT Embedded Systems**

</div>
