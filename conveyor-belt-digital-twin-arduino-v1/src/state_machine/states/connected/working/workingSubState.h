#ifndef WORKINGSUBSTATE_H
#define WORKINGSUBSTATE_H

#include "state_machine/states/connected/connectedSubState.h"
#include "state_machine/states/connected/connectedState.h"
#include "state_machine/states/connected/factory/ConnectedSubStateFactory.h"

class workingSubState : public connectedSubState
{
private:
    
public:
    workingSubState(connectedState *connectedState, ConnectedSubStateFactory* _connectedSubStateFactory) : connectedSubState(connectedState, _connectedSubStateFactory) {}


    void onEnter() override { 
        //switchSubState(); //create factory for that, that will pass itself and 
        
    }

    void onExit() override { } 
    void update() override { }
};



#endif