#include <ESP8266WiFi.h>

const char* ssid = "BattlePupus";      // Wi-Fi AP name
const char* password = "PupusPWD";     // Wi-Fi password
WiFiServer server(23);                 // TCP port

WiFiClient client;

unsigned long lastSendTime = 0;        // Timer for sending test message
unsigned long lastLedTime = 0;         // Timer for LED toggle
bool ledState = LOW;

void setup() {
    Serial.begin(115200);              // Connected to Arduino
    WiFi.mode(WIFI_AP);
    WiFi.softAP(ssid, password);

    server.begin();
    server.setNoDelay(true);

    pinMode(LED_BUILTIN, OUTPUT);      // D1 Mini onboard LED

    Serial.println("ESP Wi-Fi Serial Bridge Started!");
    Serial.print("Connect your PC to WiFi SSID: "); Serial.println(ssid);
    Serial.print("ESP IP: "); Serial.println(WiFi.softAPIP());
}

void loop() {

    // Accept new client if disconnected
    if (!client || !client.connected()) {
        client = server.available();
    }

    unsigned long currentMillis = millis();

    // -----------------------------------------
    // TCP → Arduino  (PC → ESP → Arduino)
    // -----------------------------------------
    if (client && client.connected() && client.available()) {
        char c = client.read();
        Serial.write(c);   // forward raw byte to Arduino
    }

    // -----------------------------------------
    // Arduino → TCP (Arduino → ESP → PC)
    // -----------------------------------------
    if (client && client.connected() && Serial.available()) {
        char c = Serial.read();
        client.write(c);   // forward raw byte to PC
    }

    // -----------------------------------------
    // HEARTBEAT
    // -----------------------------------------
    if (currentMillis - lastSendTime > 5000) {
        lastSendTime = currentMillis;

        if (client && client.connected()) {
            client.println("Heartbeat");
        } else {
            Serial.println("No device connected");
        }
    }

    // -----------------------------------------
    // LED Blink
    // -----------------------------------------
    if (currentMillis - lastLedTime > 500) {
        lastLedTime = currentMillis;
        ledState = !ledState;
        digitalWrite(LED_BUILTIN, ledState ? LOW : HIGH);
    }
}

