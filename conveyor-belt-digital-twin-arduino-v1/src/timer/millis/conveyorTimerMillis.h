#ifndef CONVEYORTIMERMILLIS_H
#define CONVEYORTIMERMILLIS_H 

#include <Arduino.h>

class conveyorTimerMillis
{
private:
    unsigned long _previousTime;
    unsigned long _interval;
    bool _autoReset = true;
    unsigned long _testTime;
public:

    conveyorTimerMillis(unsigned long interval){
        _interval = interval;
        //_previousTime = millis(); //I want the timer to start manually for more complex feetures.
    }

    //Start and reset do the same this. just different names for less confusion
    void startTimer(){ reset(); }
    
    void reset(){
        _previousTime = millis();
    }
    
    void enableAutoReset() { _autoReset = true; }
    void disableAutoReset() { _autoReset = false; }
    void setStartTime() {_testTime = millis();}
    void printStopTime() { int a = millis() - _previousTime; Serial.println(a);}
    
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