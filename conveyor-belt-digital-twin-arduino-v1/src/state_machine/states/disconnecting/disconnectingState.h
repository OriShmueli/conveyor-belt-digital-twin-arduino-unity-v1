#ifndef DISCONNECTING_H
#define DISCONNECTING_H


#include "state_machine/states/state.h"

class disconnectingState : public state
{
private:
    
public:
    disconnectingState(StateMachine* stateMachine, StateFactory * stateFactory) 
    : state(stateMachine, stateFactory) { }
    
    void onEnter() override { } 
    void onExit() override { } 
    void update() override { }
};



#endif