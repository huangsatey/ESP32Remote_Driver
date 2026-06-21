#include "MPU.h"
#include "ADC.h"
#include "Motor.h"
#include <Arduino.h>
#include <Wire.h>
#include "SI24R1.h"



uint8_t mpuReadCount = 0;
unsigned long lastPrintTime = 0;

void setup() {
  Serial.begin(115200);
  while (!Serial);
  Serial.println("=== 系统启动 ===");
  
  initMPU6050_DMP();

  calibrateMPU();

  initADS1110();

  radioBegin();

  initTimers();


  Serial.println("=== 系统就绪 ===");
}

void loop() {
  if (mpuDataReady) {
    mpuDataReady = false;  // 清除标志
    if (readMPU6050_Data()) {
      mpuReadCount++;
      if (mpuReadCount >= 10) {//每十次MPU触发一次ADC
        mpuReadCount = 0;
        float voltage = readBatteryVoltage();
        if (voltage > 0) {//校验电压是否正常
          gBatteryVoltage = voltage;
          gBatteryValid = true;
        } else {
          gBatteryValid = false;
        }
        Reply();//回传数据
      }
    }
  }

  // ==========================================================
  //  3. 每秒打印一次数据
  // ==========================================================
  if (millis() - lastPrintTime >= 10) {
    lastPrintTime = millis();

    // 使用全局变量 gYaw, gPitch, gRoll...
    Serial.print("Yaw:"); Serial.print(gYaw, 2);
    Serial.print(" Pitch:"); Serial.print(gPitch, 2);
    Serial.print(" Roll:"); Serial.print(gRoll, 2);
    Serial.print("  |  Accel(g): ");
    Serial.print(gAx, 3); Serial.print(", ");
    Serial.print(gAy, 3); Serial.print(", ");
    Serial.print(gAz, 3);

    if (gBatteryValid) {
      Serial.print("  |  Bat: ");
      Serial.print(gBatteryVoltage, 2);
      Serial.print("V");
    }
      Serial.print("\n");
  }

  delay(1);  // 让出 CPU
}