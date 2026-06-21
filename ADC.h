#ifndef ADC_H
#define ADC_H

#include <Wire.h>
#include <Arduino.h>
// ADS1110 默认 I2C 地址
#define ADS1110_ADDR 0x48

// 配置字节
// 格式: [ST/DRDY, SC, DR2, DR1, DR0, PGA2, PGA1, PGA0]
// 0x8C = 连续转换模式, 15SPS, PGA=1 (输入范围 0~2.048V)
#define ADS1110_CONFIG 0x8C

// 分压电阻参数 (10kΩ : 2.4kΩ)
#define R1 10000.0
#define R2 2000.0
#define DIVIDER_RATIO (R2 / (R1 + R2))   // 0.19355
#define VOLTAGE_SCALE (1.0 / DIVIDER_RATIO)  // 转换系数

// ADS1110 LSB 电压 (参考电压 2.048V, 16位ADC)
#define LSB_VOLTAGE (2.048 / 32768.0)  // 62.5µV


// 函数声明
bool initADS1110();
float readBatteryVoltage();


#endif