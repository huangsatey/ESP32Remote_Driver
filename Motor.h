#define INA1 7
#define INB1 6

#define INA2 5
#define INB2 4

#define INA3 18
#define INB3 17

#define INA4 16
#define INB4 15

#define PWM_FREQ 200000
#define resolution 8
#include <Arduino.h>

class Motor {
  public:
    Motor(int INA,int INB,bool Mirror);
    void standBy();
    void Brake();
    void Forward(int pwmDuty);
    void Back(int pwmDuty);
    void getWheelSpeed();
  private:
    int _nowSpeed;
    int _PWM_DUTY;
    int _INA;
    int _INB;
    int _Mirror;
    int _pulseCount;
    bool _INA_IS_PWM;

};