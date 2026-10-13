#include "wifi_audit.h"
#include <WiFi.h>
#include "esp_wifi.h"

static volatile uint32_t packetCounter = 0;

static void wifiPromiscuousCallback(void* buf, wifi_promiscuous_pkt_type_t type) {
    packetCounter++;
}

void initWifiAudit() {
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    delay(100);
    Serial.println("[WiFi] Interface initialized in station mode (disconnected).");
}

void scanNetworks() {
    Serial.println("\n[*] Initiating 802.11 Access Point Survey...");
    int n = WiFi.scanNetworks(false, true);
    if (n == 0) {
        Serial.println("[-] No wireless networks detected.");
    } else {
        Serial.printf("[+] Detected %d networks:\n", n);
        Serial.println("------------------------------------------------------------");
        Serial.printf("%-4s | %-24s | %-4s | %-17s | %-8s\n", "No", "SSID", "RSSI", "BSSID", "AUTH");
        Serial.println("------------------------------------------------------------");
        for (int i = 0; i < n; ++i) {
            String authType = "OPEN";
            switch (WiFi.encryptionType(i)) {
                case WIFI_AUTH_WEP: authType = "WEP"; break;
                case WIFI_AUTH_WPA_PSK: authType = "WPA"; break;
                case WIFI_AUTH_WPA2_PSK: authType = "WPA2"; break;
                case WIFI_AUTH_WPA_WPA2_PSK: authType = "WPA/WPA2"; break;
                case WIFI_AUTH_WPA3_PSK: authType = "WPA3"; break;
                default: break;
            }
            Serial.printf("%-4d | %-24.24s | %-4d | %-17s | %-8s\n",
                          i + 1,
                          WiFi.SSID(i).c_str(),
                          WiFi.RSSI(i),
                          WiFi.BSSIDstr(i).c_str(),
                          authType.c_str());
        }
        Serial.println("------------------------------------------------------------\n");
    }
}

void startChannelMonitor(uint8_t channel) {
    packetCounter = 0;
    esp_wifi_set_promiscuous(false);
    esp_wifi_set_channel(channel, WIFI_SECOND_CHAN_NONE);
    esp_wifi_set_promiscuous_rx_cb(&wifiPromiscuousCallback);
    esp_wifi_set_promiscuous(true);
    Serial.printf("[*] Promiscuous monitor active on 2.4GHz Channel %d.\n", channel);
}

void stopChannelMonitor() {
    esp_wifi_set_promiscuous(false);
    Serial.printf("[*] Monitor stopped. Total frames inspected: %u\n", packetCounter);
}
