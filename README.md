# 🪞 Smart Mirror (Basic)

## Project Information
- **Author**: Francis Masanja
- **Email**: masanjafrancis5@gmail.com
- **Username**: francis-masanja
- **License**: MIT License

![Raspberry Pi](https://img.shields.io/badge/Raspberry%20Pi-4B-green)
![MagicMirror²](https://img.shields.io/badge/MagicMirror²-2.21-yellow)
![Version](https://img.shields.io/badge/Version-1.0-green)

## Overview

A premium home decor piece that's also functional. This smart mirror uses a two-way mirror and a hidden screen to display useful information like the time, weather, and your calendar, all configured via a web page.

## Features

- **🕐 Time Display** - Shows current time with customizable formats
- **🌤️ Weather Information** - Real-time weather and forecasts
- **📅 Calendar Integration** - Display your upcoming events
- **🎨 Two-Way Mirror Design** - Premium home decor aesthetic
- **🌐 Web Configuration** - Easy setup via web browser
- **📦 Modular Modules** - Extend functionality with MagicMirror² modules

## Tech Stack

| Component | Description |
|-----------|-------------|
| **Hardware** | Raspberry Pi 4 (or 3B+), Monitor, Two-Way Mirror, Frame |
| **Software** | MagicMirror², Node.js, npm |
| **Display** | HDMI Monitor (hidden behind mirror) |

## 📁 Project Structure

```
smart-mirror-basic/
├── README.md
├── TODO.md
├── .gitattributes
├── LICENSE
├── src/
│   ├── Arduino/
│   │   └── smart-mirror.ino        # Arduino firmware (optional controls)
│   └── ESP/
│       ├── main.cpp                # ESP32 firmware (optional smart controls)
│       └── platformio.ini          # PlatformIO configuration
└── docs/
    ├── Arduino/
    │   ├── wiring-diagram.md       # Arduino wiring guide
    │   └── user-guide.md           # Arduino user manual
    └── ESP/
        ├── wiring-diagram.md       # ESP32 wiring guide
        ├── user-guide.md           # ESP32 user manual
        └── config-guide.md         # Configuration guide
```

## 🛠️ Hardware Requirements

| Component | Quantity | Notes |
|-----------|----------|-------|
| Raspberry Pi | 1 | 4B recommended (2GB+ RAM) |
| Monitor | 1 | Small size (15-24"), HDMI |
| Two-Way Mirror | 1 | Acrylic or glass, same size as monitor |
| Picture Frame | 1 | Custom or DIY to fit mirror + monitor |
| Power Supply | 1 | 5V 3A USB-C for Raspberry Pi |
| HDMI Cable | 1 | Short cable for tight spaces |
| Micro SD Card | 1 | 16GB+ Class 10 |
| GPIO Sensors (optional) | - | Motion sensor, buttons, etc. |

### Optional ESP32 Smart Controls
- ESP32 DevKit V1
- PIR Motion Sensor (for auto-on/off)
- Touch buttons for module control
- RGB LED strip for ambient lighting

## 🚀 Quick Start

### 1. Install Raspberry Pi OS

1. Download Raspberry Pi Imager from [raspberrypi.com](https://www.raspberrypi.com/software/)
2. Flash Raspberry Pi OS Lite (32-bit or 64-bit) to SD card
3. Enable SSH by creating empty file named `ssh` in boot partition
4. Configure WiFi by creating `wpa_supplicant.conf` in boot partition

### 2. Setup MagicMirror²

```bash
# Connect to Raspberry Pi via SSH
ssh pi@raspberrypi.local
password: raspberry

# Update system
sudo apt update && sudo apt upgrade -y

# Install dependencies
sudo apt install -y git nodejs npm

# Clone MagicMirror²
git clone https://github.com/MichMich/MagicMirror.git
cd MagicMirror

# Install dependencies
npm install

# Create config
cp config/config.js.sample config/config.js
nano config/config.js
```

### 3. Configure Your Mirror

Edit `config/config.js`:

```javascript
var config = {
    address: "0.0.0.0",
    port: 8080,
    basePath: "/",
    ipWhitelist: [],
    language: "en",
    timeFormat: 12,
    units: "imperial",
    modules: [
        {
            module: "clock",
            position: "top_left"
        },
        {
            module: "weather",
            position: "top_right",
            config: {
                weatherProvider: "openweathermap",
                apiKey: "YOUR_OPENWEATHER_API_KEY",
                location: "Your City",
            }
        },
        {
            module: "calendar",
            position: "bottom_left",
            config: {
                calendars: [
                    {
                        symbol: "calendar",
                        url: "webcal://YOUR_CALENDAR_URL"
                    }
                ]
            }
        },
        {
            module: "newsfeed",
            position: "bottom_right",
            config: {
                feeds: [
                    {
                        title: "News",
                        url: "https://rss.nytimes.com/services/xml/rss/nyt/HomePage.xml"
                    }
                ]
            }
        }
    ]
};
```

### 4. Auto-Start MagicMirror

```bash
# Install PM2 process manager
sudo npm install -g pm2
pm2 startup
pm2 start MagicMirror/nightlytest.sh
pm2 save

# Or use the provided startup script
sudo cp installers/pm2_MagicMirror.json /etc/pm2/conf.d/
sudo pm2 restart all
```

### 5. Build the Physical Mirror

1. **Frame Construction**
   - Build or purchase a frame deep enough to hold monitor + Pi
   - Ensure ventilation for heat dissipation
   - Add service panel for easy access

2. **Mirror Placement**
   - Mount monitor facing outward inside frame
   - Place two-way mirror in front of monitor
   - Ensure even gap between mirror and monitor

3. **Cable Management**
   - Run HDMI and power cables through frame
   - Use right-angle connectors to save space

## 📖 Documentation

| Document | Description |
|----------|-------------|
| [Arduino Wiring](docs/Arduino/wiring-diagram.md) | Arduino pin connections |
| [Arduino User Guide](docs/Arduino/user-guide.md) | Complete Arduino manual |
| [ESP32 Wiring](docs/ESP/wiring-diagram.md) | ESP32 pin connections |
| [ESP32 User Guide](docs/ESP/user-guide.md) | Complete ESP32 manual |
| [Configuration Guide](docs/ESP/config-guide.md) | Configuration settings |

## ⚙️ Configuration

### Essential Modules

| Module | Purpose | Default Position |
|--------|---------|------------------|
| Clock | Time display | top_left |
| Calendar | Event display | bottom_left |
| Weather | Weather info | top_right |
| Newsfeed | News headlines | bottom_right |
| Compliments | Motivational quotes | bottom_center |

### Custom CSS

Create `css/custom.css`:

```css
/* Dark background for better contrast */
body {
    background-color: transparent;
}

/* Module styling */
.module {
    background-color: rgba(0, 0, 0, 0.5);
    border-radius: 10px;
    padding: 10px;
    color: white;
    font-family: 'Roboto', sans-serif;
}
```

## 🐛 Troubleshooting

| Issue | Solution |
|-------|----------|
| Screen too dim | Increase monitor brightness, reduce mirror reflectivity |
| Text unreadable | Adjust font size in config, increase monitor brightness |
| MagicMirror won't start | Check Node.js version (v14+ required), check config syntax |
| Modules not loading | Verify internet connection, check API keys |
| Mirror appears dark | Ensure monitor is bright enough to show through mirror |
| Overheating | Add ventilation holes, use fan if needed |

## 🔌 Optional Smart Controls

### ESP32 Motion Detection

```cpp
#define PIR_PIN 26
#define BACKLIGHT_PIN 27

void setup() {
    pinMode(PIR_PIN, INPUT);
    pinMode(BACKLIGHT_PIN, OUTPUT);
}

void loop() {
    if (digitalRead(PIR_PIN) == HIGH) {
        // Turn on display
        digitalWrite(BACKLIGHT_PIN, HIGH);
    } else {
        // Turn off display to save power
        digitalWrite(BACKLIGHT_PIN, LOW);
    }
}
```

## 📝 License

MIT License - Feel free to modify and share!

Copyright (c) 2024 Francis Masanja

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

## 🤝 Contributing

1. Fork the repository
2. Create feature branch (`git checkout -b feature/improvement`)
3. Commit changes (`git commit -am 'Add improvement'`)
4. Push to branch (`git push origin feature/improvement`)
5. Open Pull Request

## 📧 Support

For issues and questions:
- **Email**: masanjafrancis5@gmail.com
- **GitHub**: [@francis-masanja](https://github.com/francis-masanja)

---

Made with ❤️ by Francis Masanja

