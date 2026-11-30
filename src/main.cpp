#include <Arduino.h>
#include <NimBLEDevice.h>
#include <BleKeyboard.h>

namespace {

constexpr unsigned long debounceDelayMs = 35;
constexpr uint8_t disconnectedLedPin = 0;
constexpr uint8_t connectedLedPin = 1;

struct Button {
  uint8_t pin;
  const uint8_t *mediaKey;
  bool lastReading;
  bool stableState;
  unsigned long lastChangeMs;
};

Button buttons[] = {
    {4, KEY_MEDIA_PREVIOUS_TRACK, HIGH, HIGH, 0},
    {5, KEY_MEDIA_PLAY_PAUSE, HIGH, HIGH, 0},
    {6, KEY_MEDIA_NEXT_TRACK, HIGH, HIGH, 0},
    {10, KEY_MEDIA_VOLUME_UP, HIGH, HIGH, 0},
    {21, KEY_MEDIA_VOLUME_DOWN, HIGH, HIGH, 0},
};

class MediaRemoteKeyboard : public BleKeyboard {
 public:
  using BleKeyboard::BleKeyboard;

 protected:
  void onStarted(BLEServer *) override {
    NimBLEDevice::setSecurityAuth(true, false, false);
  }
};

MediaRemoteKeyboard bleKeyboard("Simple Remote", "Simple Media");

constexpr int ledBrightness = 20;
int lastDisconnectedLedValue = -1;
int lastConnectedLedValue = -1;

void analogWriteIfChanged(uint8_t pin, int value, int &lastValue) {
  if (value != lastValue) {
    analogWrite(pin, value);
    lastValue = value;
  }
}

void updateConnectionLeds() {
  const bool connected = bleKeyboard.isConnected();
  analogWriteIfChanged(disconnectedLedPin, connected ? 0 : ledBrightness,
                       lastDisconnectedLedValue);
  analogWriteIfChanged(connectedLedPin, connected ? ledBrightness : 0,
                       lastConnectedLedValue);
}

}  // namespace

void setup() {
  pinMode(disconnectedLedPin, OUTPUT);
  pinMode(connectedLedPin, OUTPUT);

  for (const Button &button : buttons) {
    pinMode(button.pin, INPUT_PULLUP);
  }

  updateConnectionLeds();
  bleKeyboard.begin();
}

void loop() {
  updateConnectionLeds();

  const unsigned long now = millis();

  for (Button &button : buttons) {
    const bool reading = digitalRead(button.pin);
    if (reading != button.lastReading) {
      button.lastReading = reading;
      button.lastChangeMs = now;
    }

    if (reading != button.stableState &&
        now - button.lastChangeMs >= debounceDelayMs) {
      button.stableState = reading;
      if (button.stableState == LOW) {
        if (bleKeyboard.isConnected()) {
          bleKeyboard.write(button.mediaKey);
        }
      }
    }
  }
}