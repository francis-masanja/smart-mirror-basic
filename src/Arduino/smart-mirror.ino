/**
 * Smart Mirror Basic - Arduino Controller
 * 
 * This optional Arduino firmware provides additional control features
 * for the Smart Mirror project, such as touch buttons, LED indicators,
 * and motion detection.
 * 
 * Author: Francis Masanja
 * Email: masanjafrancis5@gmail.com
 * Username: francis-masanja
 * 
 * Version: 1.0
 * Date: 2024
 */

// Pin Definitions
#define TOUCH_BUTTON_1 2    // Touch button 1 - Next module
#define TOUCH_BUTTON_2 3    // Touch button 2 - Previous module
#define TOUCH_BUTTON_3 4    // Touch button 3 - Toggle display
#define MOTION_SENSOR 5     // PIR motion sensor
#define STATUS_LED 6        // Status LED
#define BACKLIGHT_PIN 7     // Display backlight control
#define BUZZER_PIN 8        // Audio feedback

// Configuration
#define MOTION_TIMEOUT 30000    // 30 seconds before turning off display
#define DEBOUNCE_DELAY 50       // Button debounce delay in ms

// State Variables
bool displayOn = true;
bool motionDetected = false;
unsigned long lastMotionTime = 0;
unsigned long lastButtonPress = 0;
int currentModule = 0;

// Module names for feedback
const char* moduleNames[] = {
    "Clock",
    "Weather",
    "Calendar",
    "News",
    "Compliments"
};
int totalModules = 5;

void setup() {
    // Initialize serial communication
    Serial.begin(115200);
    Serial.println(F("Smart Mirror Controller Starting..."));
    
    // Configure pins
    pinMode(TOUCH_BUTTON_1, INPUT_PULLUP);
    pinMode(TOUCH_BUTTON_2, INPUT_PULLUP);
    pinMode(TOUCH_BUTTON_3, INPUT_PULLUP);
    pinMode(MOTION_SENSOR, INPUT);
    pinMode(STATUS_LED, OUTPUT);
    pinMode(BACKLIGHT_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);
    
    // Set initial state
    digitalWrite(STATUS_LED, HIGH);
    digitalWrite(BACKLIGHT_PIN, HIGH);
    
    // Play startup tone
    playTone(1000, 200);
    delay(100);
    playTone(1500, 200);
    
    Serial.println(F("Smart Mirror Controller Ready!"));
    Serial.println(F("Buttons: 1=Next, 2=Prev, 3=Toggle Display"));
}

void loop() {
    // Check for motion
    checkMotion();
    
    // Check button presses
    checkButtons();
    
    // Auto-off display if no motion for timeout period
    if (displayOn && motionDetected && 
        (millis() - lastMotionTime > MOTION_TIMEOUT)) {
        toggleDisplay(false);
    }
    
    // Small delay for stability
    delay(10);
}

void checkMotion() {
    bool motion = digitalRead(MOTION_SENSOR);
    
    if (motion && !motionDetected) {
        motionDetected = true;
        lastMotionTime = millis();
        
        if (!displayOn) {
            toggleDisplay(true);
            Serial.println(F("Motion detected - Display ON"));
        }
    } else if (!motion && motionDetected) {
        motionDetected = false;
    }
}

void checkButtons() {
    // Debounce check
    if (millis() - lastButtonPress < DEBOUNCE_DELAY) {
        return;
    }
    
    // Button 1 - Next module
    if (digitalRead(TOUCH_BUTTON_1) == LOW) {
        lastButtonPress = millis();
        nextModule();
        playTone(800, 100);
    }
    
    // Button 2 - Previous module
    if (digitalRead(TOUCH_BUTTON_2) == LOW) {
        lastButtonPress = millis();
        previousModule();
        playTone(600, 100);
    }
    
    // Button 3 - Toggle display
    if (digitalRead(TOUCH_BUTTON_3) == LOW) {
        lastButtonPress = millis();
        toggleDisplay(!displayOn);
        playTone(1000, 100);
    }
}

void nextModule() {
    currentModule = (currentModule + 1) % totalModules;
    Serial.print(F("Next module: "));
    Serial.println(moduleNames[currentModule]);
    sendModuleCommand("NEXT");
}

void previousModule() {
    currentModule = (currentModule - 1 + totalModules) % totalModules;
    Serial.print(F("Previous module: "));
    Serial.println(moduleNames[currentModule]);
    sendModuleCommand("PREV");
}

void toggleDisplay(bool state) {
    displayOn = state;
    digitalWrite(BACKLIGHT_PIN, state ? HIGH : LOW);
    digitalWrite(STATUS_LED, state ? HIGH : LOW);
    
    Serial.print(F("Display turned "));
    Serial.println(state ? F("ON") : F("OFF"));
    sendModuleCommand(state ? "WAKE" : "SLEEP");
}

void sendModuleCommand(const char* command) {
    // Send command via serial to Raspberry Pi
    Serial.print(F("CMD:"));
    Serial.println(command);
    
    // Also send module index for reference
    Serial.print(F("MODULE:"));
    Serial.println(currentModule);
}

void playTone(int frequency, int duration) {
    tone(BUZZER_PIN, frequency, duration);
    delay(duration);
    noTone(BUZZER_PIN);
}

void blinkLED(int times, int delayMs) {
    for (int i = 0; i < times; i++) {
        digitalWrite(STATUS_LED, LOW);
        delay(delayMs);
        digitalWrite(STATUS_LED, HIGH);
        delay(delayMs);
    }
}

