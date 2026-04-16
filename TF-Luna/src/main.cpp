/*
 * How Fast TF-Luna test
 * Calico Rose
 * January 21, 2026
 * References: https://www.waveshare.com/wiki/TF-Luna_LiDAR_Range_Sensor#Software_Debug_2
 * https://blog.adafruit.com/2021/06/03/pin-reference-adafruit-itsybitsy-m0-express-prettypins/
 * https://www.waveshare.com/tf-luna-lidar-range-sensor.htm?srsltid=AfmBOopZq8g_zKB_KFVr6SkKxpW9J4eDo0lGQ0tNCS3qsZAWhTop3d2R
 * https://www.dfrobot.com/product-1995.html?gad_source=1&gad_campaignid=22392107167&gbraid=0AAAAADucPlDx58DUMvlpkappyRZeQcOAg&gclid=Cj0KCQiAgP_JBhD-ARIsANpEMxyFPD-jvPXWSa6gzRWfT-Zi5_2Fs3mEKQgYpnWMkPugW3hsbItHSdIaAjBPEALw_wcB
 */

#include <Arduino.h>

#include <Wire.h>
#define SLAVE_ADDRESS 0x10 // I2C Indicates the address of the secondary device
#define COMMAND 0x00       // order
#define DATA_LENGTH 9      // data length

unsigned char buf1[] = {0x5A, 0x05, 0x00, 0x01, 0x60};

void setup()
{
  Wire.begin();       // Initializes the Wire library
  Serial.begin(9600); // Initializing serial port
  while (!Serial)
  {
  }
  Serial.println("Serial setup.");
}

void loop()
{
  Wire.beginTransmission(SLAVE_ADDRESS);        // The I2C data transmission starts
  Wire.write(buf1, 5);                          // send instructions
  Wire.endTransmission();                       // The I2C data transfer is complete
  Wire.requestFrom(SLAVE_ADDRESS, DATA_LENGTH); // Request data from an I2C device
  uint8_t data[DATA_LENGTH] = {0};
  uint16_t distance = 0, strength = 0; // Data variable
  int16_t temperature = 0;
  int checksum = 0;
  int index = 0;

  while (Wire.available() > 0 && index < DATA_LENGTH)
  {
    // Serial.println("Wire is available.");
    data[index++] = Wire.read(); // Read data into an array
  }

  if (index == DATA_LENGTH)
  {
    distance = data[2] + data[3] * 256;    //  DistanceValue
    strength = data[4] + data[5] * 256;    // signal strength
    temperature = data[6] + data[7] * 256; // Chip temperature
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
    // Serial.print(" cm, strength: ");
    // Serial.print(strength);
    // Serial.print(", temperature: ");
    // Serial.println(temperature / 8.0 - 256.0);
  }

  delay(10);
}