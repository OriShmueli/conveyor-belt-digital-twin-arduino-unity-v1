
#ifndef CBUTTON_H
#define CBUTTON_H

#include <Arduino.h>
#include "util/pt.h"
#include "timer/millis/conveyorTimerMillis.h"
#include "util/task.h"




class cbutton
{
    //TODO: these are the alpha version of the code need more organization
/*
private:
    int _msTimeCounter = 0; //if counter = 2; 40 ms passed to it will fire
    int _timesToCount = 2; //2
    bool _buttonLow = false;
    bool _fireEvent = false;
    bool _buttonIsUP = true;
public:
    int getMsTimeCounter(){ return _msTimeCounter; }
    int getTimesToCount(){ return _timesToCount; }
    bool getButtonLow() { return _buttonLow; }
    bool getFireEvent() { return _fireEvent; }
    bool getButtonIsUP() { return _buttonIsUP; }
    
    void setMsTimeCounter(int newMsTimeCounter){  _msTimeCounter = newMsTimeCounter; }
    void setTimesToCount(int newTimesToCount){  _timesToCount = newTimesToCount; }
    void setButtonLow(bool newButtonLow) {  _buttonLow = newButtonLow; }
    void setFireEvent(bool newFireEvent) {  _fireEvent = newFireEvent; }
    void setButtonIsUP(bool newButtonIsUP) {  _buttonIsUP = newButtonIsUP; }
*/
private:
    pt _pt; 
    pt _ptSubTest;
    int _buttonPin;
    conveyorTimerMillis _buttonTimer; //20
    thread_task _eventTask;
    bool (*_onPressEvent)() = nullptr;
    
    void _fireOnPressEvent(){
        if(_onPressEvent != nullptr){
            _onPressEvent();
        }else{
            Serial.println("Null");
        }
    }

public:
    
    cbutton(int buttonPin, unsigned long interval) :
     _buttonPin(buttonPin), _buttonTimer(interval)
    {
        
        _buttonPin = buttonPin;
        pinMode(INPUT, _buttonPin);
        PT_INIT(&_pt);
    }
    //no button will be pressed twice and commend spam until event finished
    //not relevent because the if that responsible for checking if button is pressed is never called
    int getButtonPin(){
        return _buttonPin;
    }
    void setEventFunction(bool (*newFunction)()){
        _onPressEvent = newFunction;
    }
   
    void setEventTask(pt_task_func newThreadTask){
        PT_INIT(&_eventTask._pt);
        _eventTask.is_active = false;
        _eventTask.task_func = newThreadTask;
    }

    pt* getPt() {
        return &_pt;
    }
    pt* getPtChild(){
        return &_ptSubTest;
    }
    conveyorTimerMillis* getTimer(){
        return &_buttonTimer;
    }

    static PT_THREAD(buttonCheck(cbutton* btn)){
        PT_BEGIN(btn->getPt());
        
        while(true){

            //wait until high
            if(digitalRead(btn->getButtonPin()) == HIGH) {
                //wait until user release the button
                PT_WAIT_UNTIL(btn->getPt(), digitalRead(btn->getButtonPin()) == LOW);
                Serial.print("Button [");
                Serial.print(btn->getButtonPin());
                Serial.println("] HIGH");
                btn->getTimer()->startTimer();
                
                //TODO: DISABLE all other buttons related to this function. 

                //start proccess
                PT_WAIT_UNTIL(btn->getPt(), btn->getTimer()->ready());
                Serial.println("Button Timer check if low");
                
                PT_INIT(btn->getPtChild());
                PT_WAIT_THREAD(btn->getPt(), cbutton::checkLOWTest1(btn));
                Serial.println("Fire event");

                //T_WAIT_UNTIL(btn->getPt(), btn->_onPressEvent());
                PT_WAIT_THREAD(btn->getPt(), btn->_eventTask.task_func(&btn->_eventTask._pt));
                Serial.println("END BUTTON");
                Serial.println("---------------------------------------");
                    
            }
            
            
            //needed so the loop will not run forever
            PT_YIELD(btn->getPt());
        }

        
        PT_END(btn->getPt());
    }

    static PT_THREAD(checkLOWTest1(cbutton* btn)){
        PT_BEGIN(btn->getPtChild());
            while(true){
                if(digitalRead(btn->getButtonPin()) == LOW){
                    Serial.println("Button LOW checking again");
                    
                    //check if current timer is in use. if not use t1
                    btn->getTimer()->startTimer();
                    
                
                    PT_WAIT_UNTIL(btn->getPtChild(),  btn->getTimer()->ready());
                   
                    
                    //low 2
                    if(digitalRead(btn->getButtonPin()) == LOW){
                        Serial.println("Fire event 1");
                        PT_EXIT(btn->getPtChild());
                   
                    }else{
                        Serial.println("Button Test 2 fail, waiting 20ms more");
                        btn->getTimer()->startTimer();
                        PT_WAIT_UNTIL(btn->getPtChild(), btn->getTimer()->ready());
                    }
                
                }else{
                    Serial.println("Button Test 1 fail, waiting 20ms more");
                    btn->getTimer()->startTimer();
                    PT_WAIT_UNTIL(btn->getPtChild(), btn->getTimer()->ready());
                }  
                
            }

        PT_END(btn->getPtChild());
    } 

    
};



#endif