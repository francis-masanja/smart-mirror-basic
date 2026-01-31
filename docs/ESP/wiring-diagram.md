# ESP32 Wiring Diagram - Smart Mirror

This document provides the wiring instructions for the ESP32 controller with WiFi and MQTT support.

## Pin Layout (ESP32 DevKit V1)

```
                    ESP32 DevKit V1
                   +-----------------+
                   |                 |
    TOUCH 1 <------| IO14            |--- IO0 -----> (Boot button)
    TOUCH 2 <------| IO27            |--- IO2 -----> Built-in LED
    TOUCH 3 <------| IO26            |--- IO4 -----> RGB LED Data
                   |                 |
    MOTION ------->| IO33            |--- IO25 -----> Backlight PWM
                   |                 |--- IO32 -----> Buzzer
    GND -----------| GND             |--- 3V3 -----> 3.3V
                   |                 |--- VIN -----> 5V
    5V ------------| VIN             |
                   +-----------------+
```

## Connection Details

### Touch Buttons (Capacitive)
| ESP32 Pin | Function | Notes |
|-----------|----------|-------|
| IO14 | Touch Button 1 (Next) | Built-in touch sensor |
| IO27 | Touch Button 2 (Prev) | Built-in touch sensor |
| IO26 | Touch Button 3 (Toggle) | Built-in touch sensor |

### Sensors
| ESP32 Pin | Component | Notes |
|-----------|-----------|-------|
| IO33 | PIR Motion Sensor | VCC = 5V, GND = GND |
| IO34 | LDR (Light Sensor) | Input only, no pullup |

### Outputs
| ESP32 Pin | Component | Notes |
|-----------|-----------|-------|
| IO2 | Status LED | Built-in LED (inverted) |
| IO25 | Display Backlight | PWM capable |
| IO32 | Buzzer | PWM capable |
| IO4 | RGB LED Strip | WS2812 or similar |

## Complete Wiring Diagram

```
                         5V
                          |
                         [+] VCC (PIR)
                          |
    +---------------------+---------------------+
    |                                         |
   GND                                        |
    |                                         |
    +---+   PIR Motion Sensor                |
        |                                     |
   Signal----->[10K]-----> IO33              |
    |           GND                           |
   GND                                      |
                                              |
        Touch Pads (Capacitive)              |
                                              |
    +---+   +---+   +---+                     |
    |   |   |   |   |   |                     |
    | T1|   | T2|   | T3|                     |
    |   |   |   |   |   |                     |
    +---+   +---+   +---+                     |
      |       |       |                       |
      +---+---+---+---+                       |
          |   |   |                           |
         IO14 IO27 IO26                       |
                                              |
                    RGB LED Strip              |
                         |                    |
                    +----+----+               |
                    |         |               |
                   DATA    GND    5V          |
                    |         |    |          |
                   IO4       GND  VIN         |
                                              |
                Display Backlight             |
                         |                    |
                    +---+---+                 |
                    |       |                 |
                   PWM    GND               |
                    |       |                 |
                   IO25    GND               |
```

## Power Distribution

```
    5V 2A Power Supply
          |
          +-----> VIN (ESP32)
          |
          +-----> 5V (PIR Sensor)
          |
          +-----> 5V (RGB LEDs)
          |
          +-----> 5V (Display Backlight)
```

## WiFi Antenna Considerations

- ESP32 DevKit V1 has on-board PCB antenna
- Keep antenna area clear of metal
- Minimum 15mm clearance recommended

## Recommended Components

| Component | Specification | Quantity |
|-----------|---------------|----------|
| ESP32 DevKit V1 | 30-pin version | 1 |
| PIR Sensor | HC-SR501 | 1 |
| Buzzer | Active Piezo | 1 |
| RGB LED Strip | WS2812B 30 LEDs/m | 1m |
| Jumper Wires | Male-Female | 20 |
| Jumper Wires | Male-Male | 10 |
| Breadboard | 400-point | 1 |

## Testing

1. Install PlatformIO extension in VSCode
2. Open project: `smart-mirror-basic/src/ESP/`
3. Build: ✓ (Build button)
4. Upload: → (Upload button)
5. Open Serial Monitor at 115200 baud
6. Verify WiFi connection
7. Test touch buttons
8. Test motion detection

