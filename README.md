# Self-Charging EV IoT Project

This project demonstrates a *self-charging electric vehicle prototype* that monitors battery voltage and displays it on the Blynk app in real-time using an ESP32.

## Project Overview

The system measures the battery voltage using a voltage sensor and sends the data to the Blynk app. The dashboard shows:
- *Voltage (V)*  
- *Battery percentage (%)*

## Hardware Components

- ESP32 microcontroller  
- Voltage sensor module  
- DC motors  
- Rechargeable batteries (Li-ion 18650)  
- Buck-boost converter module  
- Wires, switches, and perfboard for connections

## Software Requirements

- Arduino IDE (or PlatformIO)  
- *Blynk Library* for ESP32  
- ESP32 Board package installed in Arduino IDE

## Wiring / Connections

1. Connect the *voltage sensor* output to ESP32 GPIO34 (analog input).  
2. Connect the battery and DC motors via a *buck-boost converter* for regulated voltage.  
3. ESP32 is powered by the battery pack.  
4. Configure WiFi credentials and Blynk token in the code.  

## Code

Upload the provided file: self_charging_EV.ino to your ESP32.  

```cpp
// Example snippet
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_TOKEN"

char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

void setup() {
  Serial.begin(115200);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {
Blynk.run();
}

## How to Run
1. Clone this repository to your local machine.
2. Install Arduino IDE and required libraries (e.g., Blynk).
3. Open the Arduino code and update the Blynk Template ID and Auth Token.
4. Upload the code to your microcontroller.
5. Connect your hardware as per the circuit diagram.
6. Open the Blynk app on your smartphone and monitor your EV dashboard.

## Notes
- Make sure the Blynk template ID and Auth Token in the code are correct.
- Voltage sensor calibration may vary depending on your hardware.
- Only tested with specific DC motor and battery specifications.
- Make sure Wi-Fi is connected for proper IoT functionality.

## Author
Jebisha Jb  


