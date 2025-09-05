// ble.h

#ifndef BLE_H
#define BLE_H

#include <BluetoothSerial.h>
#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEClient.h>
#include <BLEAdvertisedDevice.h>

#define MY_DEVICE_ADDRESS  "b8:d6:1a:40:ef:d6" // prosthetic hand BLE address

// UUIDs for the hand services
#define HAND_DIRECT_EXECUTE_SERVICE_UUID     "e0198000-7544-42c1-0000-b24344b6aa70"
#define EXECUTE_ON_WRITE_CHARACTERISTIC_UUID "e0198000-7544-42c1-0001-b24344b6aa70"
#define HAND_TRIGGER_SERVICE_UUID            "e0198002-7544-42c1-0000-b24344b6aa70"
#define TRIGGER_ON_WRITE_CHARACTERISTIC_UUID "e0198002-7544-42c1-0001-b24344b6aa70"

#define BACK_STATUS 1
#define FRONT_STATUS 2

void initBLE();
bool connectToServer();
bool isBLEConnected();
void sendBLECommand(const unsigned char* command, size_t length);

#define DT_SCAN    10000 //if not connected to BLE device scan every 10 seconds.
#define DT_SLEEP    (10 * 60 * 1000) //if not connected to BLE device go to sleep after 10 minute.
extern unsigned long t_scan;
extern unsigned long t_disconnected;
#endif
