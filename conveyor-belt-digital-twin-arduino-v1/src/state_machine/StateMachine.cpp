#include "StateMachine.h"
#include "state_machine/factory/StateFactory.h"

StateMachine::StateMachine()
{   
    _stateFactory = new StateFactory(this);
    //_currentState = _stateFactory->CreateDisconnectedState();
    //_currentState->onEnter();
    switchState(_stateFactory->CreateDisconnectedState());
    
}

void StateMachine::updateCurrentState(){
    if(_currentState != nullptr){
        _currentState->update();
    }
    
}

StateMachine::~StateMachine()
{
    if(_currentState != nullptr){
        delete _currentState;
        _currentState= nullptr;
    }    

    if(_stateFactory != nullptr){
       delete _stateFactory;
       _stateFactory = nullptr;
    }

    if(_components != nullptr){
        delete _components;
        _components = nullptr;
    }
}

void StateMachine::switchState(state* newState) {
        
    if(newState != nullptr){
        if(_currentState != nullptr) { 
            _currentState->onExit();
            delete _currentState;
        }
            
        _currentState = newState;
        _currentState->onEnter();
    }
}