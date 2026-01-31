# ESP32 User Guide - Smart Mirror

This guide explains how to use and configure the ESP32 controller with WiFi and MQTT support.

## Table of Contents

1. [Overview](#overview)
2. [Installation](#installation)
3. [Web Interface](#web-interface)
4. [MQTT Integration](#mqtt-integration)
5. [Configuration](#configuration)
6. [Troubleshooting](#troubleshooting)

---

## Overview

The ESP32 controller provides advanced smart features:
- **WiFi Connectivity**: Remote control via web interface
- **MQTT Support**: Integration with home automation (Home Assistant, etc.)
- **Touch Sensors**: Capacitive touch buttons built into ESP32
- **Web Dashboard**: Status monitoring and control
- **OTA Updates**: Over-the-air firmware updates

---

## Installation

### Hardware Setup

1. Mount the ESP32 inside the mirror frame
2. Connect components according to [wiring-diagram.md](wiring-diagram.md)
3. Ensure WiFi antenna has clearance from metal

### Software Installation

1. Install [Visual Studio Code](https://code.visualstudio.com/)
2. Install **PlatformIO** extension
3. Open project: `File → Open Folder → smart-mirror-basic/src/ESP/`
4. Build: Click ✓ (Build) button
5. Upload: Click → (Upload) button
6. Open Serial Monitor: Click 🔌 icon (Serial Monitor)

---

## Web Interface

The ESP32 runs a web server for control and monitoring.

### Access the Dashboard

1. Find ESP32 IP address from Serial Monitor:
   ```
   WiFi connected
   IP Address: 192.168.1.XXX
   ```

2. Open browser: `http://192.168.1.XXX`

### Dashboard Features

| Section | Function |
|---------|----------|
| Display | Turn display ON/OFF |
| Brightness | Slider for backlight (0-255) |
| Modules | Navigate next/previous |
| WiFi Status | Connection status |

### API Endpoints

| Endpoint | Method | Function |
|----------|--------|----------|
| `/api/status` | GET | Get current status |
| `/api/toggle?state=on\|off` | POST | Toggle display |
| `/api/brightness?level=0-255` | POST | Set brightness |
| `/api/module?action=next\|prev` | POST | Change module |
| `/api/wifi` | POST | Configure WiFi |

### Example cURL Commands

```bash
# Get status
curl http://192.168.1.XXX/api/status

# Turn on display
curl -X POST http://192.168.1.XXX/api/toggle?state=on

# Set brightness to 50%
curl -X POST http://192.168.1.XXX/api/brightness?level=128

# Next module
curl -X POST http://192.168.1.XXX/api/module?action=next
```

---

## MQTT Integration

The ESP32 can integrate with home automation systems via MQTT.

### Supported Topics

| Topic | Payload | Function |
|-------|---------|----------|
| `home/smart-mirror/toggle` | `on` / `off` | Toggle display |
| `home/smart-mirror/brightness` | `0-255` | Set brightness |
| `home/smart-mirror/next` | - | Next module |
| `home/smart-mirror/previous` | - | Previous module |
| `home/smart-mirror/status` | - | Published status |

### Home Assistant Configuration

Add to your `configuration.yaml`:

```yaml
# Smart Mirror
switch:
  - platform: mqtt
    name: "Smart Mirror Display"
    state_topic: "home/smart-mirror/status"
    command_topic: "home/smart-mirror/toggle"
    payload_on: "on"
    payload_off: "off"

light:
  - platform: mqtt
    name: "Smart Mirror Brightness"
    state_topic: "home/smart-mirror/status"
    command_topic: "home/smart-mirror/brightness"
    brightness_state_topic: "home/smart-mirror/status"
    brightness_command_topic: "home/smart-mirror/brightness"
```

---

## Configuration

### WiFi Setup

Edit `src/ESP/main.cpp`:

```cpp
const char* WIFI_SSID = "your_wifi_network";
const char* WIFI_PASSWORD = "your_wifi_password";
```

### MQTT Setup

```cpp
const char* MQTT_BROKER = "mqtt://your_mqtt_server";
const char* MQTT_USER = "mqtt_username";
const char* MQTT_PASSWORD = "mqtt_password";
const char* MQTT_TOPIC = "home/smart-mirror";
```

### Pin Configuration

```cpp
const int TOUCH_PIN_1 = 14;      // Touch 1
const int TOUCH_PIN_2 = 27;      // Touch 2
const int TOUCH_PIN_3 = 26;      // Touch 3
const int MOTION_PIN = 33;       // PIR sensor
const int BACKLIGHT_PIN = 25;    // Display PWM
const int BUZZER_PIN = 32;       // Buzzer
```

### Touch Sensitivity

```cpp
const int TOUCH_THRESHOLD = 40;  // Lower = more sensitive
```

### Timeouts

```cpp
const unsigned long MOTION_TIMEOUT = 30000;  // 30 seconds
```

---

## Troubleshooting

### Problem: WiFi won't connect

**Solution:**
1. Verify SSID and password
2. Check ESP32 proximity to router
3. Ensure 2.4GHz network (ESP32 doesn't support 5GHz)
4. Check Serial Monitor for error messages

### Problem: Web interface not accessible

**Solution:**
1. Verify IP address from Serial Monitor
2. Check firewall settings
3. Ensure device is on same network
4. Try pinging the ESP32 IP

### Problem: MQTT not working

**Solution:**
1. Verify MQTT broker is running
2. Check username/password
3. Ensure topic names match
4. Check broker logs for connection attempts

### Problem: Touch buttons unresponsive

**Solution:**
1. Increase TOUCH_THRESHOLD value
2. Ensure proper grounding
3. Check touch pad size (larger = better)
4. Avoid metal frame near touch pads

### Problem: Motion detection fails

**Solution:**
1. Adjust PIR sensor sensitivity
2. Check power supply (needs stable 5V)
3. Verify pin connection
4. Test with smartphone flashlight

---

## Maintenance

### Firmware Updates

**Via Serial:**
1. Connect USB cable
2. Build and upload in PlatformIO

**OTA (Over-the-Air):**
Use ESP32 HTTP Update server for wireless updates.

### Regular Maintenance

- [ ] Check WiFi signal strength monthly
- [ ] Clean PIR sensor lens
- [ ] Verify touch button responsiveness
- [ ] Check for firmware updates

---

## Support

For issues and questions:
- **Email**: masanjafrancis5@gmail.com
- **GitHub**: [@francis-masanja](https://github.com/francis-masanja)

