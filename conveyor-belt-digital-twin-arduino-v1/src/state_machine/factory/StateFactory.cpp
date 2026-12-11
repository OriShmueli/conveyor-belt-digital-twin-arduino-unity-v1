#include "state_machine/factory/StateFactory.h"


StateFactory::~StateFactory()
{
    if(_stateMachine != nullptr) {
        delete _stateMachine;
    }
}