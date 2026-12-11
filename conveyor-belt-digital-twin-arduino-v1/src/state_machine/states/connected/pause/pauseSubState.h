#ifndef PAUSESUBSTATE_H
#define PAUSESUBSTATE_H 

#include "state_machine/states/connected/connectedSubState.h"
#include "state_machine/states/connected/connectedState.h"
#include "state_machine/states/connected/factory/ConnectedSubStateFactory.h"

class pauseSubState : public connectedSubState
{
private:
    
public:
    pauseSubState(connectedState *connectedState, ConnectedSubStateFactory* _connectedSubStateFactory) : connectedSubState(connectedState, _connectedSubStateFactory) {}

    void onEnter() override { 

        
    } 
    void onExit() override { } 
    void update() override { }
};





#endif