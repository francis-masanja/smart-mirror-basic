# Arduino Wiring Diagram - Smart Mirror

This document provides the wiring instructions for the optional Arduino controller.

## Pin Layout

```
                    Arduino Uno/Nano
                   +-----------------+
                   |                 |
    TOUCH BTN 1 ---| D2              |--- A0 --- (Touch 1 Signal)
    TOUCH BTN 2 ---| D3              |--- A1 --- (Touch 2 Signal)
    TOUCH BTN 3 ---| D4              |--- A2 --- (Touch 3 Signal)
                   |                 |
    MOTION ------->| D5              |--- A3 --- (Motion Sensor Signal)
                   |                 |
    STATUS LED ----| D6      TX>D1   |           (USB Serial)
                   |                 |
    BACKLIGHT -----| D7      RX<D0   |           (USB Serial)
                   |                 |
    BUZZER --------| D8    GND       |--- GND
                   |                 |--- 5V
    GND -----------| GND             |--- 3.3V
                   |                 |
    5V ------------| 5V              |
                   +-----------------+
```

## Connection Details

### Touch Buttons
| Arduino Pin | Component | Notes |
|-------------|-----------|-------|
| D2 | Touch Button 1 (Next) | Use 10k pull-down resistor |
| D3 | Touch Button 2 (Prev) | Use 10k pull-down resistor |
| D4 | Touch Button 3 (Toggle) | Use 10k pull-down resistor |
| A0-A3 | Touch Pad Signals | Connect to capacitive touch pads |

### Sensors
| Arduino Pin | Component | Notes |
|-------------|-----------|-------|
| D5 | PIR Motion Sensor | VCC = 5V, GND = GND |
| A3 | (Optional) LDR | For ambient light detection |

### Outputs
| Arduino Pin | Component | Notes |
|-------------|-----------|-------|
| D6 | Status LED | Use 220Ω resistor |
| D7 | Display Backlight | NPN transistor or relay |
| D8 | Buzzer | Active piezo buzzer |

## Complete Wiring Diagram

```
                        5V
                         |
                        [+] VCC (PIR)
                         |
    +-------------------+-------------------+
    |                                       |
   GND                                      |
    |                                       |
    +---+   PIR Motion Sensor              |
        |                                   |
   Signal----->[10K]----> D5               |
    |           GND                         |
   GND                                    |
                                           |
        +--------[10K]--------+            |
        |                    |            |
   +----+-----+        +-----+-----+      |
   |          |        |           |      |
   | BUTTON 1 |        | BUTTON 2  |      |
   |    |     |        |    |      |      |
   +----+-----+        +-----+-----+      |
    |    |              |    |            |
   GND   D2            GND   D3           |
                                      +----+----+
                                      |         |
                                      | BUTTON 3|
                                      |    |    |
                                      +----+----+
                                           |
                                          GND
```

## Power Considerations

- **Arduino Uno**: Use 5V 1A power supply
- **Arduino Nano**: Use micro USB or 5V through VCC pin
- **Total Current**: ~200mA for Arduino + sensors

## Optional: Capacitive Touch Pads

Instead of physical buttons, you can use capacitive touch pads:

```
         Touch Pad (Copper tape or foil)
                  |
                  +-----[1M Resistor]-----> Arduino Pin
                  |
                  +-----[1M Resistor]-----> GND
```

Recommended pad sizes:
- Small buttons: 20mm x 20mm
- Mirror-integrated pads: 30mm x 30mm

## Testing

1. Upload the sketch: `src/Arduino/smart-mirror.ino`
2. Open Serial Monitor at 115200 baud
3. Test each button
4. Wave hand in front of PIR sensor
5. Verify LED and buzzer responses

