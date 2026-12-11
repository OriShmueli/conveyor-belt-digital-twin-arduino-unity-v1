#ifndef CONVEYORTIMERMICROS_H
#define CONVEYORTIMERMICROS_H 

#include <Arduino.h>

class conveyorTimerMicros
{
private:
    unsigned long _previousTime = 0;
    unsigned long _interval;
    bool _autoReset = true;
public:

    conveyorTimerMicros(unsigned long interval, bool autoStart = true, bool autoReset = true){
        
        _interval = interval;
        _autoReset = autoReset;
        if(autoStart){
            _previousTime = micros();
        }

         //I want the timer to start manually for more complex features.
    }

    bool isTimerStarted(){
        if(_previousTime == 0){
            return false;
        }

        return true;
    }

    //Start and reset do the same this. just different names for less confusion
    void startTimer(){ reset(); }
    
    void reset(){
        _previousTime = millis();
    }
    
    void enableAutoReset() { _autoReset = true; }
    void disableAutoReset() { _autoReset = false; }

    bool ready(){
        unsigned long currentTime = millis();
        if(currentTime - _previousTime >= _interval){
            if(_autoReset){
                _previousTime = currentTime; //this line reset the timer
            }
            return true;
        }
        return false;
    }

    void setInterval(unsigned long newInterval){
        _interval = newInterval;
    }
};

#endif