#include "state_machine/states/state.h"
#include "state_machine/stateMachine.h"

void state::switchState(state* newState){
     if(_stateMachine != nullptr){
        _stateMachine->switchState(newState);
    }
}