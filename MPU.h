#ifndef MPU_H
#define MPU_H
#include <Arduino.h>
#include <Wire.h>
#include "I2Cdev.h"
#include "MPU6050_6Axis_MotionApps20.h"

// 声明外部变量（在 MPU.cpp 中定义）
extern MPU6050 mpu;
extern bool DMPReady;
extern Quaternion q;
extern VectorInt16 aa;
extern VectorFloat gravity;
extern float ypr[3];
extern VectorInt16 aaReal;

extern float gYaw;
extern float gPitch;
extern float gRoll;
extern float gAx;
extern float gAy;
extern float gAz;
extern float gBatteryVoltage;
extern bool gBatteryValid;

extern volatile bool mpuDataReady;


class MovingAverage {//滤波器
  public:
    MovingAverage(int size);
    float update(float value);
    void reset();
    
  private:
    int _size;
    float *_buffer;
    int _index;
    float _sum;
    bool _filled;
};

extern MovingAverage filterAx;
extern MovingAverage filterAy;
extern MovingAverage filterAz;
extern MovingAverage filterYaw;
extern MovingAverage filterPitch;
extern MovingAverage filterRoll;

#endif

bool initMPU6050_DMP();
bool calibrateMPU();
bool readMPU6050_Data();

void initTimers();