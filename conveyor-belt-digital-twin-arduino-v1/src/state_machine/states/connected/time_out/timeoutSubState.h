#ifndef TIMEOUTSUBSTATE_H
#define TIMEOUTSUBSTATE_H

#include "state_machine/states/connected/connectedSubState.h"
#include "state_machine/states/connected/connectedState.h"
#include "state_machine/states/connected/factory/ConnectedSubStateFactory.h"

class timeoutSubState : public connectedSubState
{
private:
    
public:
    timeoutSubState(connectedState *connectedState, ConnectedSubStateFactory* _connectedSubStateFactory)
     : connectedSubState(connectedState, _connectedSubStateFactory) {}
  

    void onEnter() override {}
    void onExit() override {}
    void update() override { }
};



#endif
