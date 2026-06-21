#define MISO 41
#define MOSI 40
#define CE   37
#define CSN  38
#define INQ  42
#define CLK  39
#define RFADDR 0xE7E7E7E7E7LL
#define CH   100 //信道

#include <Arduino.h>
#include <SPI.h>
#include <RF24.h>
#include "MPU.h"
#include "ADC.h"


extern RF24 radio;

struct SensorData {
  float yaw;
  float pitch;
  float roll;
  float ax;
  float ay;
  float az;
  float batteryVoltage;
  uint32_t timestamp;
};

bool radioBegin();
bool Reply();

void ACK_ON();   
void ACK_OFF();  