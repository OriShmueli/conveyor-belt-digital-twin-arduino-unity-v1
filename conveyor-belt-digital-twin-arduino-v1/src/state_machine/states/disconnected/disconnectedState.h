#ifndef DISCONNECTEDSTATE_H
#define DISCONNECTEDSTATE_H


#include "state_machine/states/state.h"

class disconnectedState : public state
{
private:
    
public:
    disconnectedState(StateMachine* stateMachine, StateFactory * stateFactory)
    : state(stateMachine, stateFactory) { }
    
    void onEnter() override;
    void onExit() override;
    void update() override;

    static PT_THREAD(waitForConnection());
};


#endif