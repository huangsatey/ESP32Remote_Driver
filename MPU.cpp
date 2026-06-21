#define I2C_SDA 35
#define I2C_SCL 36
#define I2C_FREQ 400000
#define FILTER_WINDOW_SIZE 12//滤波器窗口大小

#define MPU6050_ADDR 0x68
#include <Arduino.h>
#include <Wire.h>
#include "I2Cdev.h"
#include "MPU6050_6Axis_MotionApps20.h"
#include "MPU.h"

MPU6050 mpu;

bool DMPReady = false;
uint8_t devStatus;
uint8_t FIFOBuffer[64];

Quaternion q;               //四元数容器，表示三维空间内的旋转状态
VectorInt16 aa;             //放加速度的容器
VectorFloat gravity;        //重力
float ypr[3];               //欧拉角 弧度制
VectorInt16 aaReal;         //砍掉重力的加速度

float gYaw = 0;
float gPitch = 0;
float gRoll = 0;
float gAx = 0;
float gAy = 0;
float gAz = 0;
float gBatteryVoltage = 0;
bool gBatteryValid = false;//声明全局变量

volatile bool mpuDataReady = false;//中断FLAG

MovingAverage filterAx(FILTER_WINDOW_SIZE);
MovingAverage filterAy(FILTER_WINDOW_SIZE);
MovingAverage filterAz(FILTER_WINDOW_SIZE);
MovingAverage filterYaw(FILTER_WINDOW_SIZE);
MovingAverage filterPitch(FILTER_WINDOW_SIZE);
MovingAverage filterRoll(FILTER_WINDOW_SIZE);


hw_timer_t *mpuTimer = NULL;//定时器设置
void IRAM_ATTR onMPUTimer() {
  mpuDataReady = true;
}

bool initMPU6050_DMP() {
  Wire.begin(I2C_SDA, I2C_SCL);
  Wire.setClock(I2C_FREQ);

  mpu.initialize();

  if (!mpu.testConnection()) {
    Serial.println("MPU6050 连接失败");
    return false;
  }

  devStatus = mpu.dmpInitialize();
  return true;
  }
bool calibrateMPU(){
  mpu.setXGyroOffset(0);
  mpu.setYGyroOffset(0);
  mpu.setZGyroOffset(0);
  mpu.setXAccelOffset(0);
  mpu.setYAccelOffset(0);
  mpu.setZAccelOffset(0);//重设校准
  Serial.println("MPU6050 重置");

  mpu.CalibrateAccel(40);
  Serial.println("MPU6050校准1");
  mpu.CalibrateGyro(40);
  Serial.println("MPU6050校准2");

  mpu.setDMPEnabled(true);//启动DMP读取
  DMPReady = true;
  Serial.println("MPU6050启动DMP");

  return true;
}

bool readMPU6050_Data() {
  if (!DMPReady) return false;

  if (!mpu.dmpGetCurrentFIFOPacket(FIFOBuffer)) {
    return false;
  }
  //获取数据
  mpu.dmpGetQuaternion(&q, FIFOBuffer);
  mpu.dmpGetGravity(&gravity, &q);
  mpu.dmpGetYawPitchRoll(ypr, &q, &gravity);
  
  // 原始角度（弧度 → 度）
  float rawYaw   = ypr[0] * 180.0 / M_PI;
  float rawPitch = ypr[1] * 180.0 / M_PI;
  float rawRoll  = ypr[2] * 180.0 / M_PI;

  mpu.dmpGetAccel(&aa, FIFOBuffer);
  mpu.dmpGetLinearAccel(&aaReal, &aa, &gravity);
  
  // 原始加速度（LSB → g）
  float rawAx = aaReal.x / 16384.0;
  float rawAy = aaReal.y / 16384.0;
  float rawAz = aaReal.z / 16384.0;

  //滤波
  gYaw   = filterYaw.update(rawYaw);
  gPitch = filterPitch.update(rawPitch);
  gRoll  = filterRoll.update(rawRoll);
  gAx    = filterAx.update(rawAx);
  gAy    = filterAy.update(rawAy);
  gAz    = filterAz.update(rawAz)-0.5;  

  return true;
}

void initTimers() {
  // 新版 API: timerBegin(频率) 或 timerBegin(定时器编号, 预分频器, 计数方向)
  // 如果还是报错，尝试: mpuTimer = timerBegin(1000000);  // 1MHz
  mpuTimer = timerBegin(1000000);  // 1MHz 计数频率
  timerAttachInterrupt(mpuTimer, &onMPUTimer);
  timerAlarm(mpuTimer, 5000, true, 0);  // 5ms, 自动重载
  Serial.println("定时器初始化完成: 10ms");
}

//滤波器
MovingAverage::MovingAverage(int size) {
  _size = size;
  _buffer = new float[size];
  _index = 0;
  _sum = 0;
  _filled = false;
  for (int i = 0; i < size; i++) {
    _buffer[i] = 0;
  }
}

float MovingAverage::update(float value) {
  if (!_filled) {
    // 填充阶段：直接加入
    _buffer[_index] = value;
    _sum += value;
    _index++;
    if (_index >= _size) {
      _filled = true;
      _index = 0;
    }
    return value;
  }
  
  // 正常阶段：替换最旧的值
  _sum = _sum - _buffer[_index] + value;
  _buffer[_index] = value;
  _index = (_index + 1) % _size;
  return _sum / _size;
}

void MovingAverage::reset() {
  _index = 0;
  _sum = 0;
  _filled = false;
  for (int i = 0; i < _size; i++) {
    _buffer[i] = 0;
  }
}


