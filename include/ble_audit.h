#pragma once

#ifndef BLE_AUDIT_H
#define BLE_AUDIT_H

#include <Arduino.h>

void initBleAudit();
void scanBleDevices(uint32_t durationSeconds);

#endif
