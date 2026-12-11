#ifndef STATEFACTORY_H
#define STATEFACTORY_H

#include "state_machine/states/disconnected/disconnectedState.h"
#include "state_machine/states/disconnecting/disconnectingState.h"
#include "state_machine/states/connected/connectedState.h"
#include "state_machine/states/connecting/connectingState.h"
#include "state_machine/StateMachine.h"

class StateFactory
{
private:
    StateMachine *_stateMachine = nullptr;
public:
    StateFactory(StateMachine* stateMachine)
     : _stateMachine(stateMachine) { }
    ~StateFactory();

    disconnectedState* CreateDisconnectedState(){
        return new disconnectedState(_stateMachine, this);
    }

    disconnectingState* CreateDisconnectingState(){
        return new disconnectingState(_stateMachine, this);
    }

    connectingState* CreateConnectingState(){
        return new connectingState(_stateMachine, this);
    }

    connectedState* CreateConnectedState(){
        return new connectedState(_stateMachine, this);
    }
};



#endif