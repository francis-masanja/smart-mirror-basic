# Arduino User Guide - Smart Mirror

This guide explains how to use and configure the Arduino controller for your Smart Mirror.

## Table of Contents

1. [Overview](#overview)
2. [Installation](#installation)
3. [Operation](#operation)
4. [Configuration](#configuration)
5. [Troubleshooting](#troubleshooting)

---

## Overview

The Arduino controller adds physical interaction capabilities to your Smart Mirror:
- **Touch Buttons**: Navigate between modules, toggle display
- **Motion Detection**: Auto-wake when someone approaches
- **Status Indicators**: LED feedback for system status
- **Audio Feedback**: Buzzer tones for button presses

---

## Installation

### Hardware Setup

1. Mount the Arduino inside the mirror frame
2. Connect sensors according to [wiring-diagram.md](wiring-diagram.md)
3. Ensure proper ventilation
4. Route cables neatly

### Software Installation

1. Download and install [Arduino IDE](https://www.arduino.cc/en/software)
2. Open `src/Arduino/smart-mirror.ino`
3. Select your board: **Tools → Board → Arduino Uno/Nano**
4. Select port: **Tools → Port**
5. Click **Upload** (→ arrow button)

---

## Operation

### Button Functions

| Button | Action | Function |
|--------|--------|----------|
| Touch 1 | Tap | Next module |
| Touch 2 | Tap | Previous module |
| Touch 3 | Tap | Toggle display ON/OFF |
| All 3 | Press 3s | Reset to Clock module |

### LED Indicators

| LED State | Meaning |
|-----------|---------|
| Solid ON | System OK, display ON |
| Slow Blink | Display OFF, waiting for motion |
| Fast Blink | Button pressed |
| Off | Power issue |

### Buzzer Sounds

| Sound | Meaning |
|-------|---------|
| 1 short beep | Button press acknowledged |
| 2 short beeps | Display toggled |
| 1 long beep | Motion detected |
| Startup melody | System starting |

---

## Configuration

### Opening the Sketch

1. Open Arduino IDE
2. File → Open → `smart-mirror-basic/src/Arduino/smart-mirror.ino`

### Key Configuration Options

```cpp
// Pin Definitions
#define TOUCH_BUTTON_1 2
#define TOUCH_BUTTON_2 3
#define TOUCH_BUTTON_3 4
#define MOTION_SENSOR 5
#define STATUS_LED 6
#define BACKLIGHT_PIN 7
#define BUZZER_PIN 8

// Timing Configuration
#define MOTION_TIMEOUT 30000    // 30 seconds before auto-off
#define DEBOUNCE_DELAY 50       // Button debounce in ms
```

### Customizing Modules

Edit the `moduleNames` array to match your MagicMirror² modules:

```cpp
const char* moduleNames[] = {
    "Clock",           // Default
    "Weather",         // Your weather module
    "Calendar",        // Your calendar module
    "News",            // Newsfeed module
    "Compliments"      // Compliments module
};
int totalModules = 5;
```

### Changing Timeouts

```cpp
// Motion timeout (milliseconds)
#define MOTION_TIMEOUT 60000    // 1 minute

// Alarm duration (if using buzzer as alarm)
#define ALARM_DURATION_MS 5000
```

---

## Troubleshooting

### Problem: Arduino not recognized

**Solution:**
1. Check USB cable connection
2. Try different USB port
3. Install [CH340 drivers](https://learn.sparkfun.com/tutorials/how-to-install-ch340-drivers/all)
4. Restart Arduino IDE

### Problem: Buttons not responding

**Solution:**
1. Check wiring connections
2. Verify pin numbers match your setup
3. Check for loose jumper wires
4. Test with multimeter for continuity

### Problem: Motion sensor always triggers

**Solution:**
1. Adjust sensitivity potentiometer on PIR sensor
2. Increase MOTION_TIMEOUT value
3. Check for heat sources near sensor
4. Shield sensor from direct light

### Problem: No buzzer sound

**Solution:**
1. Check buzzer polarity (+ leg to Arduino pin)
2. Verify BUZZER_PIN definition
3. Test buzzer separately with 5V

### Problem: Serial output garbled

**Solution:**
1. Set Serial Monitor baud rate to 115200
2. Check baud rate in sketch matches

---

## Maintenance

### Regular Checks

- [ ] Verify all connections are secure
- [ ] Clean PIR sensor lens (dust reduces sensitivity)
- [ ] Check for signs of overheating
- [ ] Test button responsiveness monthly

### Cleaning

1. Power off the system
2. Use compressed air to remove dust
3. Clean mirror surface with appropriate cleaner
4. Reassemble and test

---

## Support

For issues and questions:
- **Email**: masanjafrancis5@gmail.com
- **GitHub**: [@francis-masanja](https://github.com/francis-masanja)

