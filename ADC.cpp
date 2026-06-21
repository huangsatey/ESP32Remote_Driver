#include "ADC.h"
#include <Arduino.h>
bool initADS1110() {
  Wire.beginTransmission(ADS1110_ADDR);
  Wire.write(ADS1110_CONFIG);
  uint8_t error = Wire.endTransmission();
  
  if (error != 0) {
    Serial.print("ADS1110 初始化失败，错误码: ");
    Serial.println(error);
    return false;
  }
  
  Serial.println("ADS1110 初始化成功");
  return true;
}

float readBatteryVoltage() {
    // 1. 从 ADS1110 读取原始数据
  Wire.requestFrom(ADS1110_ADDR, 2);
  
  if (Wire.available() < 2) {
    return -1.0;  // 读取失败
  }
  
  uint8_t msb = Wire.read();
  uint8_t lsb = Wire.read();
  int16_t adcValue = (msb << 8) | lsb;
  
  // 2. 计算 ADS1110 输入电压
  float vin = adcValue * LSB_VOLTAGE;  // 62.5µV × ADC值
  // 3. 还原为电池实际电压
  float batteryVoltage = vin * VOLTAGE_SCALE;  // × 5.1667
  
  return batteryVoltage;
}
