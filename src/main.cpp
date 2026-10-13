#include <Arduino.h>
#include "config.h"
#include "wifi_audit.h"
#include "ble_audit.h"

void printHelp() {
    Serial.println("\nAvailable Diagnostics Commands:");
    Serial.println("  1 - Scan 802.11 Wireless Access Points");
    Serial.println("  2 - Run Channel Monitor on Channel 6 (5s)");
    Serial.println("  3 - Scan Bluetooth Low Energy (BLE) Peripherals (5s)");
    Serial.println("  h - Print this help menu");
    Serial.print("Select command > ");
}

void setup() {
    Serial.begin(SERIAL_BAUD);
    delay(1000);

    Serial.println(BRUCE_BANNER);
    Serial.printf("Firmware Version: %s\n", BRUCE_VERSION);
    Serial.println("Initializing Hardware Security Subsystems...");

    pinMode(STATUS_LED_PIN, OUTPUT);
    digitalWrite(STATUS_LED_PIN, HIGH);

    initWifiAudit();
    initBleAudit();

    digitalWrite(STATUS_LED_PIN, LOW);
    Serial.println("[+] System ready.");
    printHelp();
}

void loop() {
    if (Serial.available() > 0) {
        char cmd = Serial.read();
        while (Serial.available()) Serial.read(); // flush newline

        switch (cmd) {
            case '1':
                scanNetworks();
                printHelp();
                break;
            case '2':
                startChannelMonitor(6);
                delay(5000);
                stopChannelMonitor();
                printHelp();
                break;
            case '3':
                scanBleDevices(5);
                printHelp();
                break;
            case 'h':
            case 'H':
                printHelp();
                break;
            default:
                break;
        }
    }
    delay(10);
}
