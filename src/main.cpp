#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "MAX30105.h"

#define SDA_PIN 21
#define SCL_PIN 22

Adafruit_SSD1306 display(128, 64, &Wire, -1);
MAX30105 sensor;
bool oledOk = false, maxOk = false, mpuOk = false;

void setup() {
  Serial.begin(115200);
  delay(1500);
  Wire.begin(SDA_PIN, SCL_PIN);

  oledOk = display.begin(SSD1306_SWITCHCAPVCC, 0x3C, true, false);
  Serial.println(oledOk ? "OLED started" : "OLED FAILED");

  maxOk = sensor.begin(Wire, I2C_SPEED_FAST);
  if (maxOk) {
    sensor.setup();
    sensor.setPulseAmplitudeRed(0x1F);   // red LED on
    sensor.setPulseAmplitudeGreen(0);
  }
  Serial.println(maxOk ? "MAX30102 started" : "MAX30102 FAILED");

  Wire.beginTransmission(0x68);          // wake the MPU6050
  Wire.write(0x6B);
  Wire.write(0x00);
  mpuOk = (Wire.endTransmission() == 0);
  Serial.println(mpuOk ? "MPU6050 started" : "MPU6050 FAILED");
}

void loop() {
  long ir = maxOk ? sensor.getIR() : 0;

  int16_t az = 0;
  if (mpuOk) {
    Wire.beginTransmission(0x68);
    Wire.write(0x3F);                    // ACCEL_ZOUT_H
    Wire.endTransmission(false);
    if (Wire.requestFrom((uint8_t)0x68, (uint8_t)2) == 2) {
      az = (Wire.read() << 8) | Wire.read();
    }
  }

  Serial.printf("IR=%ld  az=%d\n", ir, az);

  if (oledOk) {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("PulseNest test");
    display.printf("IR: %ld\n", ir);
    display.printf("az: %d\n", az);
    display.println(ir > 50000 ? "FINGER" : "no finger");
    display.display();
  }
  delay(200);
}
