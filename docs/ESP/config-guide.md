# Configuration Guide - Smart Mirror ESP32

This guide covers all configuration options for the ESP32 controller.

## Table of Contents

1. [Basic Configuration](#basic-configuration)
2. [WiFi Settings](#wifi-settings)
3. [MQTT Setup](#mqtt-setup)
4. [Touch Sensitivity](#touch-sensitivity)
5. [Display Settings](#display-settings)
6. [Advanced Options](#advanced-options)

---

## Basic Configuration

Edit `src/ESP/main.cpp` to customize your setup.

### System Settings

```cpp
// System version and identification
#define FIRMWARE_VERSION "1.0"
#define DEVICE_NAME "Smart-Mirror"
```

### Pin Configuration

```cpp
// Touch pins (use touch pins for best results)
const int TOUCH_PIN_1 = 14;      // GPIO14
const int TOUCH_PIN_2 = 27;      // GPIO27
const int TOUCH_PIN_3 = 26;      // GPIO26

// Digital pins
const int MOTION_PIN = 33;       // PIR sensor input
const int STATUS_LED_PIN = 2;    // Built-in LED
const int BACKLIGHT_PIN = 25;    // PWM output for backlight
const int BUZZER_PIN = 32;       // Buzzer output
const int RGB_LED_PIN = 4;       // WS2812 RGB LED
```

---

## WiFi Settings

### Static IP Configuration (Optional)

```cpp
// Uncomment to use static IP
// #define STATIC_IP
// #define IP_ADDRESS 192.168.1.100
// #define GATEWAY 192.168.1.1
// #define SUBNET 255.255.255.0
// #define DNS_SERVER 8.8.8.8
```

### WiFi Power Save Mode

```cpp
// Disable WiFi power saving for better performance
WiFi.setSleep(false);
```

### Access Point Mode (Fallback)

If WiFi connection fails, ESP32 creates its own hotspot:

```cpp
const char* AP_SSID = "Smart-Mirror-Setup";
const char* AP_PASSWORD = "smartmirror123";
```

---

## MQTT Setup

### Broker Connection

```cpp
const char* MQTT_BROKER = "mqtt://192.168.1.50";  // Your broker IP
const int MQTT_PORT = 1883;
const char* MQTT_USER = "homeassistant";
const char* MQTT_PASSWORD = "your_mqtt_password";
```

### Topic Configuration

```cpp
const char* MQTT_TOPIC = "home/smart-mirror";

// Topics will be:
// home/smart-mirror/status
// home/smart-mirror/toggle
// home/smart-mirror/brightness
// home/smart-mirror/next
// home/smart-mirror/previous
```

### Home Assistant Auto-Discovery

Enable auto-discovery for automatic entity creation:

```cpp
#define HOMEASSISTANT_DISCOVERY true

// Discovery topics will be:
// homeassistant/switch/smart-mirror/config
// homeassistant/light/smart-mirror/config
```

---

## Touch Sensitivity

### Threshold Configuration

```cpp
// Touch threshold (0-100)
// Lower = more sensitive, Higher = less sensitive
// Adjust based on your touch pad size
const int TOUCH_THRESHOLD = 40;

// Individual pin thresholds (optional)
// touchAttachInterrupt(TOUCH_PIN_1, touch1Callback, 30);
// touchAttachInterrupt(TOUCH_PIN_2, touch35Callback, 30);
// touchAttachInterrupt(TOUCH_PIN_3, touch3Callback, 30);
```

### Recommended Thresholds by Pad Size

| Pad Size | Recommended Threshold |
|----------|----------------------|
| Small (20mm) | 30-35 |
| Medium (30mm) | 35-45 |
| Large (50mm) | 45-55 |
| Very Large (100mm) | 55-65 |

---

## Display Settings

### Backlight Control

```cpp
// PWM settings
const int PWM_FREQUENCY = 5000;    // 5 kHz
const int PWM_CHANNEL = 0;         // LEDC channel 0
const int PWM_RESOLUTION = 8;      // 8-bit (0-255)

// Default brightness
int defaultBrightness = 200;
```

### Auto-Dimming

```cpp
// Enable auto-dimming based on ambient light
#define AUTO_DIM_ENABLED true
#define AUTO_DIM_PIN 34             // LDR analog pin
#define DIM_THRESHOLD_LOW 1000      // Dark environment
#define DIM_THRESHOLD_HIGH 2000     // Bright environment
#define DIM_BRIGHTNESS_LOW 50       // 20% brightness
#define DIM_BRIGHTNESS_HIGH 255     // 100% brightness
```

---

## Advanced Options

### Serial Communication with Raspberry Pi

The ESP32 sends commands to MagicMirror² via serial:

```cpp
// Serial settings
#define SERIAL_BAUD 115200

// Commands sent to Raspberry Pi:
// CMD:NEXT - Next module
// CMD:PREV - Previous module
// CMD:WAKE - Turn display on
// CMD:SLEEP - Turn display off
// MODULE:X - Current module index
```

### RGB LED Configuration

```cpp
// RGB LED type
#define LED_TYPE WS2812B
#define LED_COUNT 30
#define LED_ORDER GRB

// Animation settings
#define LED_BRIGHTNESS 100
#define LED_ANIMATION_SPEED 50
```

### OTA Update Settings

```cpp
#define OTA_HOSTNAME "smart-mirror-esp32"
#define OTA_PASSWORD "otapassword123"
#define OTA_PORT 3232
```

### Logging Configuration

```cpp
// Serial debug level
#define DEBUG_LEVEL DEBUG_VERBOSE

// Possible levels:
// DEBUG_ERROR (0)
// DEBUG_WARN (1)
// DEBUG_INFO (2)
// DEBUG_DEBUG (3)
// DEBUG_VERBOSE (4)
```

---

## Complete Configuration Example

```cpp
// ==================== WiFi Configuration ====================
const char* WIFI_SSID = "MyWiFiNetwork";
const char* WIFI_PASSWORD = "MyWiFiPassword";

// ==================== MQTT Configuration ====================
const char* MQTT_BROKER = "192.168.1.100";
const int MQTT_PORT = 1883;
const char* MQTT_USER = "mqtt_user";
const char* MQTT_PASSWORD = "mqtt_pass";
const char* MQTT_TOPIC = "home/smart-mirror";

// ==================== Pin Definitions ====================
const int TOUCH_PIN_1 = 14;
const int TOUCH_PIN_2 = 27;
const int TOUCH_PIN_3 = 26;
const int MOTION_PIN = 33;
const int STATUS_LED_PIN = 2;
const int BACKLIGHT_PIN = 25;
const int BUZZER_PIN = 32;

// ==================== Configuration ====================
const unsigned long MOTION_TIMEOUT = 30000;
const unsigned long DEBOUNCE_DELAY = 50;
const int TOUCH_THRESHOLD = 40;
```

---

## Saving Configuration

After making changes:

1. **Save the file**
2. **Rebuild**: Click ✓ in PlatformIO
3. **Upload**: Click → in PlatformIO
4. **Monitor**: Check Serial Monitor for startup messages

---

## Support

For issues and questions:
- **Email**: masanjafrancis5@gmail.com
- **GitHub**: [@francis-masanja](https://github.com/francis-masanja)

