#include "state_machine/states/connected/connectedSubState.h"
#include "state_machine/states/connected/factory/ConnectedSubStateFactory.h"
#include "state_machine/states/connected/connectedState.h"

void connectedSubState::switchSubState(connectedSubState* newSubState) { 
        if(_connectedState != nullptr){
            _connectedState->switchSubState(newSubState);
        }
    }