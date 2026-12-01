# Smart Walking Stick (IoT)

## Project Overview
A smart walking stick prototype that detects nearby obstacles using an ultrasonic sensor and alerts the user through a buzzer and LED. The ESP32 connects to Wi-Fi and sends distance and obstacle-status data to ThingSpeak.

## Features
- Obstacle detection using an ultrasonic sensor
- Buzzer and LED alerts when an obstacle is detected
- ESP32 Wi-Fi connectivity
- ThingSpeak cloud updates every 20 seconds
- Serial Monitor output for distance and obstacle status

## Hardware Components
- ESP32 development board
- Ultrasonic sensor (HC-SR04 or compatible)
- Buzzer
- LED
- Jumper wires
- Breadboard / walking stick mounting arrangement
- Suitable power supply

## Pin Connections
| Component | ESP32 pin |
|---|---:|
| Ultrasonic TRIG | GPIO 5 |
| Ultrasonic ECHO | GPIO 18 |
| Buzzer | GPIO 25 |
| LED | GPIO 2 |

**Important:** Check the ultrasonic sensor's ECHO voltage. Many HC-SR04 modules output 5V; use an appropriate voltage divider or level shifter so the ESP32's 3.3V GPIO is not exposed to 5V.

## Software and Setup
1. Install the Arduino IDE.
2. Install ESP32 board support in Arduino IDE and select the correct ESP32 board and port.
3. Open `WALKING_STICK/WALKING_STICK.ino`.
4. Replace the placeholders below with your own credentials:
   - `YOUR_WIFI_SSID`
   - `YOUR_WIFI_PASSWORD`
   - `YOUR_THINGSPEAK_WRITE_API_KEY`
5. Create/configure a ThingSpeak channel with:
   - Field 1: Distance (cm)
   - Field 2: Buzzer Status
   - Field 3: Obstacle Status
6. Upload the sketch to the ESP32 and open Serial Monitor at 115200 baud.

## Data Sent to ThingSpeak
- Field 1: measured distance in centimeters
- Field 2: buzzer status (0/1)
- Field 3: obstacle status (0/1)

## Security
Do not commit real Wi-Fi credentials or ThingSpeak API keys to a public repository. Keep them private and replace any credentials that were previously exposed in a shared file.

## Note
This is an assistive prototype and should not be treated as a certified mobility or safety device. Test it carefully and retain normal mobility aids and precautions.
