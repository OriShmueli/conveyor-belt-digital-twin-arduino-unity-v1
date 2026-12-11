#ifndef LED_H
#define LED_H

#include <arduino.h>

//Task Table or Dynamic Function Pointer Array,
//need to add this 

#define redPin 11
#define greenPin 10
enum ledType {
        green,
        red
    };
struct led{
    void init();
    bool isOn = false;
    
    bool isLedGreenOn = false;
    bool isLedRedOn = false;

    //TODO: the led class need more work
    void switchLed(bool state, ledType type){
        switch (type)
        {
        case ledType::green:
            if(!isLedGreenOn){
                digitalWrite(redPin, !state);
                digitalWrite(greenPin, state);
                isLedRedOn = false;
                isLedGreenOn = true;
            }
            break;
        case ledType::red:
            if(!isLedRedOn){
                digitalWrite(greenPin, !state);
                digitalWrite(redPin, state);
                isLedRedOn = true;
                isLedGreenOn = false;
            }
            break;
        
        default:
            break;
        }
    }

    void on(ledType type){
        switchLed(HIGH, type);
        //switch2(HIGH, type);
    }

    void switch2(bool state, ledType type){
        switch (type)
        {
        case ledType::green:
            digitalWrite(redPin, !state);
            digitalWrite(greenPin, state);
            break;
        case ledType::red:
            digitalWrite(greenPin, !state);
            digitalWrite(redPin, state);
            break;
        
        default:
            break;
        }
    }
    /*void off(ledType type){
        switchLed(LOW, type);
    }*/
};


void led::init(){
    pinMode(redPin, OUTPUT);
    pinMode(greenPin, OUTPUT);
}

#endif