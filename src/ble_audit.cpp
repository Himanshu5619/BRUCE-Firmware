#include "ble_audit.h"
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>

class AuditAdvertisedDeviceCallbacks: public BLEAdvertisedDeviceCallbacks {
    void onResult(BLEAdvertisedDevice advertisedDevice) {
        Serial.printf("[BLE] Dev: %s | RSSI: %d dBm",
                      advertisedDevice.getAddress().toString().c_str(),
                      advertisedDevice.getRSSI());
        if (advertisedDevice.haveName()) {
            Serial.printf(" | Name: \"%s\"", advertisedDevice.getName().c_str());
        }
        if (advertisedDevice.haveServiceUUID()) {
            Serial.printf(" | UUID: %s", advertisedDevice.getServiceUUID().toString().c_str());
        }
        Serial.println();
    }
};

void initBleAudit() {
    BLEDevice::init("BRUCE-Audit-Kit");
    Serial.println("[BLE] Bluetooth Low Energy subsystem initialized.");
}

void scanBleDevices(uint32_t durationSeconds) {
    Serial.printf("\n[*] Scanning Bluetooth Low Energy peripherals for %u seconds...\n", durationSeconds);
    BLEScan* pBLEScan = BLEDevice::getScan();
    pBLEScan->setAdvertisedDeviceCallbacks(new AuditAdvertisedDeviceCallbacks());
    pBLEScan->setActiveScan(true);
    pBLEScan->setInterval(100);
    pBLEScan->setWindow(99);
    pBLEScan->start(durationSeconds, false);
    pBLEScan->clearResults();
    Serial.println("[+] BLE scan sequence completed.\n");
}
