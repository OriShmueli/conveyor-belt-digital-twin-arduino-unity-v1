#ifndef COMPONENTS_H
#define COMPONENTS_H

//#include "timer/millis/conveyorTimerMillis.h"
#include "button/cbutton.h"
#include "encoder/conveyorEncoder.h"
#include "motor/motor.h"
#include "led/led.h"

led _led;
cbutton _on(13, 20);
cbutton _off(12, 20);
conveyorEncoder _encoder;
motor _motor;
//conveyorTimerMillis timerMillis;

struct Components
{
    cbutton &on;            
    cbutton &off;
    conveyorEncoder& encoder;
    motor& m_motor;
    led &m_led;
    //conveyorTimerMillis& timerMillis;       
    
    void componentsInit(){
        encoder.init();
        m_motor.init();
        m_led.init();
    }

    void loop(){
        cbutton::buttonCheck(&on);
        cbutton::buttonCheck(&off);
    }
};

Components components { _on, _off, _encoder, _motor, _led};

#endif
