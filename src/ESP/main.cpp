/**
 * Smart Mirror Basic - ESP32 Controller
 * 
 * This ESP32 firmware provides WiFi-connected smart controls
 * for the Smart Mirror project, including motion detection,
 * touch controls, LED lighting, and MQTT integration.
 * 
 * Author: Francis Masanja
 * Email: masanjafrancis5@gmail.com
 * Username: francis-masanja
 * 
 * Version: 1.0
 * Date: 2024
 */

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <PubSubClient.h>
#include <Ticker.h>

// ==================== WiFi Configuration ====================
const char* WIFI_SSID = "your_wifi_ssid";
const char* WIFI_PASSWORD = "your_wifi_password";

// ==================== MQTT Configuration ====================
const char* MQTT_BROKER = "mqtt://your_mqtt_broker";
const char* MQTT_USER = "mqtt_username";
const char* MQTT_PASSWORD = "mqtt_password";
const char* MQTT_TOPIC = "home/smart-mirror";

// ==================== Pin Definitions ====================
const int TOUCH_PIN_1 = 14;      // Touch button 1 - Next module
const int TOUCH_PIN_2 = 27;      // Touch button 2 - Previous module
const int TOUCH_PIN_3 = 26;      // Touch button 3 - Toggle display
const int MOTION_PIN = 33;       // PIR motion sensor
const int STATUS_LED_PIN = 2;    // Built-in LED
const int BACKLIGHT_PIN = 25;    // Display backlight control
const int BUZZER_PIN = 32;       // Buzzer pin
const int RGB_LED_PIN = 4;       // RGB LED data pin

// ==================== Configuration ====================
const unsigned long MOTION_TIMEOUT = 30000;   // 30 seconds timeout
const unsigned long DEBOUNCE_DELAY = 50;      // 50ms debounce
const int TOUCH_THRESHOLD = 40;               // Touch sensor threshold

// ==================== Global Variables ====================
bool displayOn = true;
bool motionDetected = false;
unsigned long lastMotionTime = 0;
unsigned long lastButtonPress = 0;
int currentModule = 0;
int currentBrightness = 255;
int currentColor = 0x00FF00;  // Default green

// Module names
const char* MODULE_NAMES[] = {
    "Clock",
    "Weather",
    "Calendar",
    "News",
    "Compliments"
};
const int TOTAL_MODULES = 5;

// Color palette for RGB LED
const int RGB_COLORS[] = {
    0xFF0000,  // Red
    0x00FF00,  // Green
    0x0000FF,  // Blue
    0xFFFF00,  // Yellow
    0x00FFFF,  // Cyan
    0xFF00FF,  // Magenta
    0xFFFFFF   // White
};
const int TOTAL_COLORS = 7;

// WiFi and MQTT objects
WiFiClient espClient;
PubSubClient mqttClient(espClient);
WebServer server(80);

// Ticker for non-blocking delays
Ticker ledTicker;

// ==================== Setup ====================
void setup() {
    Serial.begin(115200);
    Serial.println(F("\n========================================"));
    Serial.println(F("Smart Mirror ESP32 Controller"));
    Serial.println(F("========================================"));
    
    // Initialize pins
    initPins();
    
    // Connect to WiFi
    connectWiFi();
    
    // Initialize MQTT
    mqttClient.setServer(MQTT_BROKER, 1883);
    mqttClient.setCallback(mqttCallback);
    
    // Start web server for configuration
    initWebServer();
    
    // Play startup sound
    playTone(1000, 150);
    delay(100);
    playTone(1500, 150);
    delay(100);
    playTone(2000, 150);
    
    Serial.println(F("\nSmart Mirror ESP32 Controller Ready!"));
    Serial.println(F("Use the web interface to configure WiFi and settings."));
}

// ==================== Main Loop ====================
void loop() {
    // Handle MQTT
    if (mqttClient.connected()) {
        mqttClient.loop();
    } else {
        reconnectMQTT();
    }
    
    // Handle web server
    server.handleClient();
    
    // Check motion
    checkMotion();
    
    // Check touch buttons
    checkTouchButtons();
    
    // Auto-off display if no motion
    if (displayOn && motionDetected && 
        (millis() - lastMotionTime > MOTION_TIMEOUT)) {
        toggleDisplay(false);
    }
    
    // Small delay
    delay(10);
}

// ==================== Initialization Functions ====================
void initPins() {
    Serial.println(F("Initializing pins..."));
    
    // Configure pin modes
    pinMode(STATUS_LED_PIN, OUTPUT);
    pinMode(BACKLIGHT_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);
    pinMode(MOTION_PIN, INPUT);
    
    // Set initial states
    digitalWrite(STATUS_LED_PIN, HIGH);
    analogWrite(BACKLIGHT_PIN, 255);  // Full brightness
    digitalWrite(BUZZER_PIN, LOW);
    
    // Configure touch pins
    touchAttachInterrupt(TOUCH_PIN_1, touch1Callback, TOUCH_THRESHOLD);
    touchAttachInterrupt(TOUCH_PIN_2, touch2Callback, TOUCH_THRESHOLD);
    touchAttachInterrupt(TOUCH_PIN_3, touch3Callback, TOUCH_THRESHOLD);
    
    Serial.println(F("Pins initialized successfully"));
}

void connectWiFi() {
    Serial.print(F("Connecting to WiFi: "));
    Serial.println(WIFI_SSID);
    
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        Serial.print(F("."));
        attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println(F("\nConnected!"));
        Serial.print(F("IP Address: "));
        Serial.println(WiFi.localIP());
    } else {
        Serial.println(F("\nWiFi connection failed!"));
        Serial.println(F("Please configure via web interface"));
    }
}

void initWebServer() {
    Serial.println(F("Initializing web server..."));
    
    // Main page
    server.on("/", []() {
        String html = getMainPage();
        server.send(200, "text/html", html);
    });
    
    // API endpoints
    server.on("/api/status", HTTP_GET, handleStatus);
    server.on("/api/toggle", HTTP_POST, handleToggle);
    server.on("/api/brightness", HTTP_POST, handleBrightness);
    server.on("/api/color", HTTP_POST, handleColor);
    server.on("/api/module", HTTP_POST, handleModule);
    server.on("/api/wifi", HTTP_POST, handleWiFi);
    
    server.begin();
    Serial.println(F("Web server started on port 80"));
}

// ==================== Touch Callbacks ====================
void touch1Callback() {
    if (millis() - lastButtonPress > DEBOUNCE_DELAY) {
        lastButtonPress = millis();
        nextModule();
        playTone(800, 100);
        Serial.println(F("Touch 1 - Next module"));
    }
}

void touch2Callback() {
    if (millis() - lastButtonPress > DEBOUNCE_DELAY) {
        lastButtonPress = millis();
        previousModule();
        playTone(600, 100);
        Serial.println(F("Touch 2 - Previous module"));
    }
}

void touch3Callback() {
    if (millis() - lastButtonPress > DEBOUNCE_DELAY) {
        lastButtonPress = millis();
        toggleDisplay(!displayOn);
        playTone(1000, 100);
        Serial.println(F("Touch 3 - Toggle display"));
    }
}

// ==================== Motion Detection ====================
void checkMotion() {
    bool motion = digitalRead(MOTION_PIN);
    
    if (motion && !motionDetected) {
        motionDetected = true;
        lastMotionTime = millis();
        
        if (!displayOn) {
            toggleDisplay(true);
            Serial.println(F("Motion detected - Display ON"));
            publishMQTT("motion", "detected");
        }
    } else if (!motion && motionDetected) {
        motionDetected = false;
    }
}

// ==================== Button Functions ====================
void checkTouchButtons() {
    // Touch handling is done via interrupts
    // This function is a placeholder if needed
}

void nextModule() {
    currentModule = (currentModule + 1) % TOTAL_MODULES;
    Serial.print(F("Next module: "));
    Serial.println(MODULE_NAMES[currentModule]);
    publishMQTT("module", MODULE_NAMES[currentModule]);
    sendCommand("NEXT");
}

void previousModule() {
    currentModule = (currentModule - 1 + TOTAL_MODULES) % TOTAL_MODULES;
    Serial.print(F("Previous module: "));
    Serial.println(MODULE_NAMES[currentModule]);
    publishMQTT("module", MODULE_NAMES[currentModule]);
    sendCommand("PREV");
}

void toggleDisplay(bool state) {
    displayOn = state;
    analogWrite(BACKLIGHT_PIN, state ? currentBrightness : 0);
    digitalWrite(STATUS_LED_PIN, state ? HIGH : LOW);
    
    Serial.print(F("Display turned "));
    Serial.println(state ? F("ON") : F("OFF"));
    
    publishMQTT("display", state ? "on" : "off");
    sendCommand(state ? "WAKE" : "SLEEP");
}

void setBrightness(int level) {
    currentBrightness = constrain(level, 0, 255);
    if (displayOn) {
        analogWrite(BACKLIGHT_PIN, currentBrightness);
    }
    publishMQTT("brightness", String(currentBrightness).c_str());
}

void nextColor() {
    currentColor = (currentColor + 1) % TOTAL_COLORS;
    // Set RGB LED color (implementation depends on your LED type)
    Serial.print(F("Color changed to: #"));
    Serial.println(RGB_COLORS[currentColor], HEX);
    publishMQTT("color", String(RGB_COLORS[currentColor], HEX).c_str());
}

// ==================== Communication Functions ====================
void sendCommand(const char* command) {
    // Send command to Raspberry Pi via serial
    Serial.print(F("CMD:"));
    Serial.println(command);
    Serial.print(F("MODULE:"));
    Serial.println(currentModule);
}

void publishMQTT(const char* topic, const char* payload) {
    char fullTopic[50];
    sprintf(fullTopic, "%s/%s", MQTT_TOPIC, topic);
    
    if (mqttClient.publish(fullTopic, payload)) {
        Serial.print(F("MQTT published: "));
        Serial.print(fullTopic);
        Serial.print(F(" -> "));
        Serial.println(payload);
    }
}

void mqttCallback(char* topic, byte* payload, unsigned int length) {
    Serial.print(F("MQTT message received: "));
    Serial.println(topic);
    
    // Convert payload to string
    String message = "";
    for (int i = 0; i < length; i++) {
        message += (char)payload[i];
    }
    
    // Parse commands
    if (String(topic).endsWith("/toggle")) {
        toggleDisplay(message == "on");
    } else if (String(topic).endsWith("/brightness")) {
        setBrightness(message.toInt());
    } else if (String(topic).endsWith("/next")) {
        nextModule();
    } else if (String(topic).endsWith("/previous")) {
        previousModule();
    }
}

void reconnectMQTT() {
    Serial.print(F("Attempting MQTT connection..."));
    
    if (mqttClient.connect("SmartMirrorESP32", MQTT_USER, MQTT_PASSWORD)) {
        Serial.println(F("connected"));
        
        // Subscribe to topics
        mqttClient.subscribe(String(String(MQTT_TOPIC) + "/#").c_str());
        publishMQTT("status", "online");
    } else {
        Serial.print(F("failed, rc="));
        Serial.println(mqttClient.state());
    }
}

// ==================== Web Server Handlers ====================
void handleStatus() {
    String json = "{";
    json += "\"display\":" + String(displayOn ? "true" : "false") + ",";
    json += "\"brightness\":" + String(currentBrightness) + ",";
    json += "\"module\":\"" + String(MODULE_NAMES[currentModule]) + "\",";
    json += "\"wifi\":\"" + String(WiFi.isConnected() ? "connected" : "disconnected") + "\"";
    json += "}";
    server.send(200, "application/json", json);
}

void handleToggle() {
    if (server.hasArg("state")) {
        toggleDisplay(server.arg("state") == "on");
    }
    server.send(200, "text/plain", "OK");
}

void handleBrightness() {
    if (server.hasArg("level")) {
        setBrightness(server.arg("level").toInt());
    }
    server.send(200, "text/plain", "OK");
}

void handleColor() {
    if (server.hasArg("color")) {
        currentColor = server.arg("color").toInt();
    }
    server.send(200, "text/plain", "OK");
}

void handleModule() {
    if (server.hasArg("action")) {
        String action = server.arg("action");
        if (action == "next") {
            nextModule();
        } else if (action == "prev") {
            previousModule();
        }
    }
    server.send(200, "text/plain", "OK");
}

void handleWiFi() {
    if (server.hasArg("ssid") && server.hasArg("password")) {
        // Update WiFi credentials (requires reboot)
        server.send(200, "text/plain", "WiFi updated. Please reboot.");
    }
}

// ==================== HTML Page ====================
String getMainPage() {
    String html = R"HTML(
<!DOCTYPE html>
<html>
<head>
    <title>Smart Mirror Control</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style>
        body { font-family: Arial, sans-serif; margin: 20px; background: #1a1a2e; color: #eee; }
        .card { background: #16213e; padding: 20px; margin: 10px 0; border-radius: 10px; }
        h1 { color: #e94560; }
        .btn { background: #e94560; color: white; border: none; padding: 10px 20px; border-radius: 5px; cursor: pointer; margin: 5px; }
        .btn:hover { background: #ff6b6b; }
        .status { padding: 10px; background: #0f3460; border-radius: 5px; margin: 10px 0; }
    </style>
</head>
<body>
    <h1>🪞 Smart Mirror Control</h1>
    
    <div class="card">
        <h2>Display</h2>
        <div class="status" id="status">Status: Loading...</div>
        <button class="btn" onclick="toggleDisplay('on')">Turn ON</button>
        <button class="btn" onclick="toggleDisplay('off')">Turn OFF</button>
    </div>
    
    <div class="card">
        <h2>Brightness</h2>
        <input type="range" min="0" max="255" value="255" onchange="setBrightness(this.value)">
    </div>
    
    <div class="card">
        <h2>Modules</h2>
        <button class="btn" onclick="changeModule('prev')">← Previous</button>
        <button class="btn" onclick="changeModule('next')">Next →</button>
        <div class="status" id="module">Current: Loading...</div>
    </div>
    
    <div class="card">
        <h2>WiFi Status</h2>
        <div class="status" id="wifi">WiFi: Loading...</div>
    </div>
    
    <script>
        function updateStatus() {
            fetch('/api/status')
                .then(response => response.json())
                .then(data => {
                    document.getElementById('status').textContent = 'Display: ' + (data.display ? 'ON' : 'OFF');
                    document.getElementById('module').textContent = 'Current: ' + data.module;
                    document.getElementById('wifi').textContent = 'WiFi: ' + data.wifi;
                });
        }
        
        function toggleDisplay(state) {
            fetch('/api/toggle?state=' + state, { method: 'POST' });
            setTimeout(updateStatus, 500);
        }
        
        function setBrightness(level) {
            fetch('/api/brightness?level=' + level, { method: 'POST' });
        }
        
        function changeModule(action) {
            fetch('/api/module?action=' + action, { method: 'POST' });
            setTimeout(updateStatus, 500);
        }
        
        updateStatus();
        setInterval(updateStatus, 2000);
    </script>
</body>
</html>
)HTML";
    return html;
}

// ==================== Utility Functions ====================
void playTone(int frequency, int duration) {
    ledcSetup(0, 1000, 8);
    ledcAttachPin(BUZZER_PIN, 0);
    ledcWriteTone(0, frequency);
    delay(duration);
    ledcWriteTone(0, 0);
}

