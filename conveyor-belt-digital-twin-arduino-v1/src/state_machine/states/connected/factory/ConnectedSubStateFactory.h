#ifndef CONNECTEDSUBSTATEFACTORY_H
#define CONNECTEDSUBSTATEFACTORY_H

#include "state_machine/factory/StateFactory.h"
#include "state_machine/states/connected/connectedState.h"
#include "state_machine/states/connected/pause/pauseSubState.h"
#include "state_machine/states/connected/time_out/timeoutSubState.h"
#include "state_machine/states/connected/working/workingSubState.h"

class ConnectedSubStateFactory : public StateFactory
{
private:
    connectedState *_connectedState = nullptr;
public:
    ConnectedSubStateFactory(connectedState *connectedState)
     : StateFactory(connectedState->getStateMachine()),
     _connectedState(connectedState) {  }
    
    ~ConnectedSubStateFactory();

    pauseSubState* CreatePauseSubState(){
        return new pauseSubState(_connectedState, this);
    }

    timeoutSubState* CreateTimeoutSubState(){
        return new timeoutSubState(_connectedState, this);
    }

    workingSubState* CreateWorkingSubState(){
        return new workingSubState(_connectedState, this);
    }
};

ConnectedSubStateFactory::~ConnectedSubStateFactory()
{
}

#endif
