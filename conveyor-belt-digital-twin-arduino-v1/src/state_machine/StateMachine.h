#ifndef STATEMACHINE_H
#define STATEMACHINE_H

#include "states/state.h"
#include "util/components.h"

//TODO: change state machine to there is no new, create a struct and declear all 
//      classes inside. save them in pointer in state machine or something as current state.
//      save this state machine somewhere else befor starting.

class StateFactory;

class StateMachine
{
private:
    state* _currentState = nullptr;
    StateFactory *_stateFactory = nullptr;
    Components *_components = nullptr;
public:
    StateMachine();
    ~StateMachine();

    void switchState(state* newState);
    void updateCurrentState();   
    
    StateFactory* getStateFactory() {
        return _stateFactory;
    }

    void setComponents(Components &newComponents){ _components = &newComponents; }

    //void switchSubState(state* newSubState);
};


#endif