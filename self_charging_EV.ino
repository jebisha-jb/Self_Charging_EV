#define BLYNK_TEMPLATE_ID "TMPL3BNn5RNCe"
#define BLYNK_TEMPLATE_NAME "self charging EV"
#define BLYNK_AUTH_TOKEN "wIv8q_YiYh_u9InL_44t47AfME6wsV0J"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// === WiFi Credentials ===
char ssid[] = "jebisha";
char pass[] = "jebisha2345";

// === Voltage Sensor Configuration ===
const int sensorPin = 34;                  // GPIO34
const float vRef = 3.3;                    // ADC reference voltage
const int adcResolution = 4095;            // 12-bit ADC
const float calibratedDividerRatio = 5.71; // Your calibrated divider ratio

// Battery range
const float minVoltage = 0.0;
const float maxVoltage = 7.0;

BlynkTimer timer;

void sendVoltageToBlynk() {
  int analogValue = analogRead(sensorPin);
  float voltageAtADC = (analogValue * vRef) / adcResolution;
  float actualVoltage = voltageAtADC * calibratedDividerRatio;

  // Clamp actualVoltage within expected range
  if (actualVoltage > maxVoltage) actualVoltage = maxVoltage;
  if (actualVoltage < minVoltage) actualVoltage = minVoltage;

  // Calculate battery percentage
  float batteryPercentage = ((actualVoltage - minVoltage) / (maxVoltage - minVoltage)) * 100.0;
  batteryPercentage = constrain(batteryPercentage, 0, 100); // Keep within 0–100%

  // Debug output
  Serial.print("Analog Value: ");
  Serial.print(analogValue);
  Serial.print(" | Voltage at ADC: ");
  Serial.print(voltageAtADC, 2);
  Serial.print(" V | Actual Voltage: ");
  Serial.print(actualVoltage, 2);
  Serial.print(" V | Battery: ");
  Serial.print(batteryPercentage, 0);
  Serial.println("%");

  // Send to Blynk
  Blynk.virtualWrite(V0, actualVoltage);      // Voltage to V0
  Blynk.virtualWrite(V1, batteryPercentage);  // Battery % to V1
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  timer.setInterval(1000L, sendVoltageToBlynk); // Every 1 sec
}

void loop() {
  Blynk.run();
  timer.run();
}
