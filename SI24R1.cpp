#include <Arduino.h>
#include "SI24R1.h"
#include <SPI.h>
#include <RF24.h>
#include "MPU.h"
#include "ADC.h"

RF24 radio(CE, CSN);
const uint64_t pipeAddress = RFADDR;

bool radioBegin(){
  SPI.begin(CLK, MISO, MOSI, CSN);

  if (!radio.begin()) {
      Serial.println("SI24R1 初始化失败");
      return false;
    }else{
      Serial.println("SI24R1 初始化成功");
    }

  radio.setChannel(CH);
  radio.setPALevel(RF24_PA_MAX, true); 

  radio.setDataRate(RF24_2MBPS); // 设置速率: RF24_250KBPS, RF24_1MBPS, RF24_2MBPS
  radio.openWritingPipe(pipeAddress); // 设置发送通道地址
  Serial.println("SI24R1 初始化设置完成");
  return true;
}

bool Reply(){
  radio.stopListening();
  ACK_OFF();//测试使用
  SensorData txData;
  txData.yaw   = gYaw;
  txData.pitch = gPitch;
  txData.roll  = gRoll;
  txData.ax    = gAx;
  txData.ay    = gAy;
  txData.az    = gAz;
  txData.batteryVoltage = gBatteryVoltage;
  txData.timestamp = millis();

  // 发送
  bool result = radio.write(&txData, sizeof(txData));
  Serial.println(result);
  return result;
}

void ACK_ON(){
  radio.setAutoAck(true);
  radio.setRetries(15, 15);
  Serial.println("ACK 开启");
}
void ACK_OFF(){
  radio.setAutoAck(false);
  radio.setRetries(0, 0);
  Serial.println("ACK 关闭");
}