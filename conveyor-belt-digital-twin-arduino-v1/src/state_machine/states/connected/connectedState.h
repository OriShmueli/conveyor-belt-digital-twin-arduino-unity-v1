#ifndef CONNECTED_H
#define CONNECTED_H

#include "state_machine/states/state.h"
#include "state_machine/states/connected/connectedSubState.h"
#include "state_machine/states/connected/factory/ConnectedSubStateFactory.h"
#include "state_machine/states/connected/working/workingSubState.h"


class connectedState : public state
{
private:
    connectedSubState* _currentSubState = nullptr;
    ConnectedSubStateFactory *_connectedSubStateFactory = nullptr;
public:
    connectedState(StateMachine* stateMachine, StateFactory * stateFactory) : state(stateMachine, stateFactory) { }
    ~connectedState() override;
    void update() override { }
    void onEnter() override {
        if(_currentSubState != nullptr){
            //problem
        }
        _connectedSubStateFactory = new ConnectedSubStateFactory(this);
        _currentSubState = (connectedSubState)_connectedSubStateFactory->CreateWorkingSubState();
        _currentSubState->onEnter();
    } 

    void onExit() override { 
        if(_currentSubState != nullptr){
            _currentSubState->onExit();
            delete _currentSubState;
        }

        if(_connectedSubStateFactory != nullptr){
            delete _connectedSubStateFactory;
        }
    } 

    StateFactory* getFactory(){
        return getStateFactory();
    }

    StateMachine* getMachine(){
        return getStateMachine();
    }

    void switchSubState(connectedSubState *newSubState){
        if(_currentSubState != nullptr){
            _currentSubState->onExit();
            delete _currentSubState;
            _currentSubState = newSubState;
            _currentSubState->onEnter();
        }
    }
};

connectedState::~connectedState(){
    state::~state();
    delete _currentSubState;
    delete _connectedSubStateFactory;
    //show error cause if, _currentSubState != nullptr, its a problem
}


#endif