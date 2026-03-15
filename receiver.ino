#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <FastLED.h>
#include <esp_gap_ble_api.h>

#define LED_PIN       13
#define NUM_LEDS      10
#define LED_TYPE      WS2812B
#define COLOR_ORDER   GRB
#define LED_BRIGHTNESS 25   // fixed brightness

CRGB leds[NUM_LEDS];

BLEScan *pScanner;
int scanTime = 2;   // shorter scans = faster refresh

void setup() {
  FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(LED_BRIGHTNESS);

  Serial.begin(115200);
  BLEDevice::init("BRACELET_RECEIVER");

  // also max RX-side radio power setting
  BLEDevice::setPower(ESP_PWR_LVL_P9);

  pScanner = BLEDevice::getScan();
  pScanner->setActiveScan(true);

  // more aggressive scan settings
  // interval must be >= window
  pScanner->setInterval(100);
  pScanner->setWindow(90);

  fill_solid(leds, NUM_LEDS, CRGB::Blue);
  FastLED.show();
}

void showColor(CRGB color) {
  fill_solid(leds, NUM_LEDS, color);
  FastLED.show();
}

void loop() {
  int rssi = -100;  // default if beacon not found

  BLEScanResults *foundDevices = pScanner->start(scanTime, false);

  for (int i = 0; i < foundDevices->getCount(); i++) {
    BLEAdvertisedDevice device = foundDevices->getDevice(i);

    Serial.print("Name: ");
    Serial.println(device.getName().c_str());
    Serial.print("RSSI: ");
    Serial.println(device.getRSSI());

    if (device.getName() == "BRACELET_BEACON") {
      rssi = device.getRSSI();
      break;
    }
  }

  // color-only mapping
  if (rssi >= -55) {
    showColor(CRGB::Red);         // very close
  } else if (rssi >= -65) {
    showColor(CRGB::Orange);      // close
  } else if (rssi >= -75) {
    showColor(CRGB::Green);       // medium
  } else if (rssi >= -85) {
    showColor(CRGB::Blue);        // far
  } else {
    showColor(CRGB::Purple);      // very far / barely detected
  }

  delay(100);
}
