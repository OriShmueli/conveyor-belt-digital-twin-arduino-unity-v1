#include "motor.h"

motor::motor() : _kickTimer(50)
{
    PT_INIT(&_ptLeft);
    PT_INIT(&_ptRight);
    //Serial.println("Motor init");
    isInit = true;
}

void motor::init() {
    pinMode(ENA, OUTPUT);
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
}

void motor::setSpeed(uint8_t newSpeed) {

    if(newSpeed > 255){
        newSpeed = 255;
    }
    
    if(newSpeed < 0){
        newSpeed = 0;
    }
    _speed = newSpeed;
    analogWrite(ENA, static_cast<int>(_speed));
}

bool motor::left() {
    //TODO: needed to open an sub thread for this function. not like this

    //_rightFlag = true;
    //_stopFlag = true;
    
    if(!_isLeft){
        if(_left(&_ptLeft, _kickTimer, *this) == PT_ENDED){
            _isLeft = true;
            _isRight = false;
            return true;
        }

        return false;
    }

    //return true to end this
    return true;
    
    //utilFunctions::fireOnce(, _leftFlag); //need kick so dont not fire once. need work.
}

bool motor::right() {
    //_leftFlag = true;
    //_stopFlag = true;

    if(!_isRight){
        if(_right(&_ptRight, _kickTimer, *this) == PT_ENDED){
            _isLeft = false;
            _isRight = true;
            return true;
        }

        return false;
    }

    //return true to end this
    return true;
    
}

void motor::stop() {
    //_rightFlag = true;
    //_leftFlag = true;
    analogWrite(ENA, 0);
}

motor::~motor()
{
}

PT_THREAD(motor::_left(pt* _pt, conveyorTimerMillis &timer, motor& _motor)){
    PT_BEGIN(_pt);    
        // kick the gear box at full speed for 50 ms.
        // And then start with the desired speed.
        timer.startTimer();
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, HIGH);
        analogWrite(ENA, 255); 
        
        PT_WAIT_UNTIL(_pt, timer.ready());
        
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, HIGH);
        analogWrite(ENA, static_cast<int>(_motor._speed));
    PT_END(_pt); 
}


PT_THREAD(motor::_right(pt* _pt, conveyorTimerMillis &timer, motor& _motor)){
    PT_BEGIN(_pt);    
        // kick the gear box at full speed for 50 ms.
        // And then start with the desired speed.
        timer.startTimer();
        digitalWrite(IN1, HIGH);
        digitalWrite(IN2, LOW);
        analogWrite(ENA, 255);
        
        PT_WAIT_UNTIL(_pt, timer.ready());
        
        digitalWrite(IN1, HIGH);
        digitalWrite(IN2, LOW);
        analogWrite(ENA, static_cast<int>(_motor._speed));
    PT_END(_pt); 
}