#ifndef STATE_H
#define STATE_H

#include "util/pt.h"

class StateMachine;
class StateFactory;

class state
{
private:
    StateMachine *_stateMachine = nullptr;
    StateFactory *_stateFactory = nullptr;
    pt _ptState;

public:
    state(StateMachine* stateMachine, StateFactory * stateFactory) :
     _stateMachine(stateMachine), _stateFactory(stateFactory) {
        PT_INIT(&_ptState);
    }

    virtual ~state() { delete _stateMachine; delete _stateFactory; };
    virtual void onEnter() = 0;
    virtual void onExit() = 0;
    virtual void update() = 0;

    void switchState(state* newState);
    StateFactory* getStateFactory(){ return _stateFactory; }
    StateMachine* getStateMachine(){ return _stateMachine; }
    pt* getPtState(){ return &_ptState; }
};

#endif 