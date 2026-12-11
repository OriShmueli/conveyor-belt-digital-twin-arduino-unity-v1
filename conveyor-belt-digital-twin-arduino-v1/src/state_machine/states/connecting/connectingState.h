#ifndef CONNECTING_H
#define CONNECTING_H

#include "../state.h"

class connectingState : public state
{
private:
    
public:
    connectingState(StateMachine* stateMachine, StateFactory * stateFactory) 
    : state(stateMachine, stateFactory) { }
    
    void onEnter() override { } 
    void onExit() override { } 
    void update() override { }
};


#endif