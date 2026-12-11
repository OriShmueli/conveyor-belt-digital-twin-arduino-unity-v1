#ifndef MOTOR_H
#define MOTOR_H
#include <Arduino.h>
#include "util/pt.h"
#include "timer/millis/conveyorTimerMillis.h"


#define ENA 9 //must be pwm 
#define IN1 2
#define IN2 3

class motor
{
private:
    conveyorTimerMillis _kickTimer;
    pt _ptLeft;
    pt _ptRight;
    uint8_t _speed = 255;
    
    
    //bool _leftFlag = true;
    //bool _rightFlag = true;
    //bool _stopFlag = true;

    bool _isLeft = false;
    bool _isRight = false;

public:
    motor();
    ~motor();
    static PT_THREAD(_left(pt* _pt, conveyorTimerMillis &timer, motor& _motor));
    static PT_THREAD(_right(pt* _pt, conveyorTimerMillis &timer, motor& _motor));
    /*static PT_THREAD(test(pt* _pt, motor& m, conveyorTimerMillis &timer)) { 
        PT_BEGIN(_pt);
        PT_YIELD(_pt);
        PT_END(_pt);
    }*/
    pt* getLeftPt(){
        return &_ptLeft;
    }

    pt* getRightPt(){
        return &_ptRight;
    }

    conveyorTimerMillis* getTimer(){
        return &_kickTimer;
    }

    void setSpeed(uint8_t newSpeed);
    bool isInit = false;
    void init();
    //int getTimer(){ return _kickTimer.; }
    bool left();

    bool right();

    void stop();
};


#endif