#pragma once

#ifndef WIFI_AUDIT_H
#define WIFI_AUDIT_H

#include <Arduino.h>

void initWifiAudit();
void scanNetworks();
void startChannelMonitor(uint8_t channel);
void stopChannelMonitor();

#endif
