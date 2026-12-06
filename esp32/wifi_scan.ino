#include <WiFi.h>

void setup() {
    Serial.begin(115200);
    WiFi.mode(WIFI_STA);

    Serial.println("Scanning WiFi networks...");

    int networks = WiFi.scanNetworks();

    for (int i = 0; i < networks; i++) {
        Serial.print("SSID: ");
        Serial.print(WiFi.SSID(i));

        Serial.print(" | Signal: ");
        Serial.print(WiFi.RSSI(i));

        Serial.print(" dBm | Channel: ");
        Serial.print(WiFi.channel(i));

        Serial.println();
    }
}

void loop() {}
