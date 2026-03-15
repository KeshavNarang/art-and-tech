#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>

void setup() {
  Serial.begin(115200);

  BLEDevice::init("BRACELET_BEACON");
  BLEDevice::setPower(ESP_PWR_LVL_P9);  // max BLE power

  BLEServer *pServer = BLEDevice::createServer();
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();

  pAdvertising->start();

  Serial.println("Beacon started");
}

void loop() {
  delay(1000);
}
