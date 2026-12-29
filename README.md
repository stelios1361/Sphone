# Sphone

A touchscreen phone I built around an ESP32 and a GSM module, with its own little operating system. **It was never finished.**

<p>
  <img src="photos/home-balloons.jpg" width="24%" alt="The home screen">
  <img src="photos/home-blue.jpg" width="24%" alt="The home screen with the weather">
  <img src="photos/board-parts.jpg" width="24%" alt="Everything laid out on the board">
  <img src="photos/cardboard.jpg" width="24%" alt="The cardboard version">
</p>

## What it does

- Home screen with time, signal, Wi-Fi, Bluetooth and battery icons
- Dialer, and screens for incoming, outgoing and connected calls
- Time and signal strength from the mobile network
- Lock screen with a wallpaper

The contacts page only shows test names, and the Wi-Fi, Bluetooth and battery icons are only pictures for now.

## Parts

- ESP32
- SIM900 GSM shield
- 240 × 320 colour touchscreen, with an XPT2046 touch controller
- GPS module
- MPU6050 motion sensor and APDS-9960 proximity sensor
- SD card, vibration motor, buzzer, flashlight, silence switch and power key

## Pins

These are the ESP32 pins used in the code.

| What | Pin |
| --- | --- |
| GSM | RX 32, TX 33 |
| GSM power key | 25 |
| GPS | RX 16, TX 17 |
| Touch CS | 15 |
| SD card CS | 12 |
| Screen backlight | 26 |
| Flashlight | 27 |
| Vibration motor | 14 |
| Buzzer | 13 |
| Charging detection | 34 |
| Power key | 35 |
| Silence switch | 39 |

The screen's own pins are set in the `User_Setup.h` file of the TFT_eSPI library.

## What's in here

| Folder | What it is |
| --- | --- |
| [`code/Sphone_Os_v1.0`](code/Sphone_Os_v1.0) | The phone's software |
| [`code/sphone_lockscreen`](code/sphone_lockscreen) | The lock screen, a separate test |
| [`code/demo_code_sphone`](code/demo_code_sphone) | Hardware test: sensors, GPS, buttons, flashlight and vibration |
| [`code/sphone_atcommands`](code/sphone_atcommands) | For typing commands straight to the GSM module |
| [`icons`](icons) | The icons, with Piskel files for some of them |
| [`photos`](photos) | The build, from the first drawing to the home screen |

**Libraries:** TFT_eSPI and XPT2046_Touchscreen. The hardware test also needs Adafruit MPU6050, Adafruit APDS9960 and TinyGPSPlus.

The names and phone numbers in the code are made up, and the lock screen has a plain wallpaper here instead of the one in the photos. The weather icon is from OpenWeather.

## How it went

| When | What |
| --- | --- |
| March 2022 | First icons, and the weather received over GSM |
| April 2022 | Home screen, dialer, call screens and contacts |
| July 2023 | Wallpapers and the lock screen |
| February 2024 | Last changes, for now |

![An incoming call, seen from the GSM module](photos/incoming-call.png)
