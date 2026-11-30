# Simple Media Remote

A Bluetooth remote control for your computer's active media player. The
ESP32-C3 sends standard Bluetooth HID media events and works with applications
such as Spotify. No API key or network access is required.

## Buttons and wiring

Connect one side of each push button to the specified GPIO and the other side
to GND. The internal pull-up resistors are enabled in the firmware, so no
external resistors are needed. Use the GPIO numbers printed on the ESP32-C3
SuperMini board.

| Function | ESP32 GPIO |
| --- | ---: |
| Previous track | 4 |
| Play / pause | 5 |
| Next track | 6 |
| Increase system volume | 10 |
| Decrease system volume | 21 |

Connect the red LED to GPIO 0 and the green LED to GPIO 1. Connect each LED's
anode to its GPIO through a current-limiting resistor, and its cathode to GND.
The red LED lights up when the remote is not connected over Bluetooth; the
green LED lights up when it is connected.

Do not connect the buttons to 5 V.

## Build and use

1. Open the project in PlatformIO and build/upload the `esp32-c3-supermini`
   environment.
2. Turn on the remote and pair **Simple Remote** using **Add device →
   Bluetooth**.
3. Open Spotify or another media player and press the buttons.

The media buttons control the active media player on the computer. The volume
buttons change the computer's system volume, not a separate volume setting in
the media player. The buttons work when the remote is connected to the
computer over Bluetooth.

## AI disclaimer

Everything is entirely vibe coded by CoPilot. I have not done anything except change a few GPIOs.

I know how to code, I just wanted something quicker.
