#include "Motor.h"
#include <Arduino.h>

#include "Motor.h"

Motor::Motor(int INA, int INB, bool Mirror) {
  _INA = INA;
  _INB = INB;
  _Mirror = Mirror;
  _PWM_DUTY = 0;
  _pulseCount = 0;
  _INA_IS_PWM = true;
  
  pinMode(_INA, OUTPUT);
  pinMode(_INB, OUTPUT);
  ledcAttach(_INA, PWM_FREQ, resolution);//预绑定
}

void Motor::standBy() {
  digitalWrite(_INA, HIGH);
  digitalWrite(_INB, HIGH);
}

void Motor::Brake() {
  digitalWrite(_INA, LOW);
  digitalWrite(_INB, LOW);
}

void Motor::Forward(int pwmDuty) {
  _PWM_DUTY = pwmDuty;
  if (!_Mirror) {
    if(!_INA_IS_PWM){//如果INA不是PWM接口就把INA设置为PWM接口
    ledcDetachPin(_INB);
    ledcAttach(_INA, PWM_FREQ, resolution);
    _INA_IS_PWM = true;
  }
    ledcWrite(_INA, _PWM_DUTY);
    digitalWrite(_INB, LOW);
  }else{
    if(_INA_IS_PWM){
      ledcDetachPin(_INA);
      ledcAttach(_INB, PWM_FREQ, resolution);
      _INA_IS_PWM = false;
    }
    ledcWrite(_INB, _PWM_DUTY);
    digitalWrite(_INA, LOW);
  }
}

void Motor::Back(int pwmDuty) {
  _PWM_DUTY = pwmDuty;
  if (_Mirror) {                        //逻辑与上面相反
    if(!_INA_IS_PWM){//如果INA不是PWM接口就把INA设置为PWM接口
    ledcDetachPin(_INB);
    ledcAttach(_INA, PWM_FREQ, resolution);
    _INA_IS_PWM = true;
  }
    ledcWrite(_INA, _PWM_DUTY);
    digitalWrite(_INB, LOW);
  }else{
    if(_INA_IS_PWM){
      ledcDetachPin(_INA);
      ledcAttach(_INB, PWM_FREQ, resolution);
      _INA_IS_PWM = false;
    }
    ledcWrite(_INB, _PWM_DUTY);
    digitalWrite(_INA, LOW);
  }
}

float Motor::getWheelSpeed() {
  return _wheelSpeed;
}

