#ifndef CONNECTEDSUBSTATE_H
#define CONNECTEDSUBSTATE_H

#include "state_machine/states/state.h"


class connectedState;
class ConnectedSubStateFactory;

class connectedSubState : public state
{
private:
    connectedState* _connectedState = nullptr;
    ConnectedSubStateFactory *_connectedSubStateFactory = nullptr;
public:
    connectedSubState(connectedState* connectedState, ConnectedSubStateFactory* connectedSubStateFactory) 
    : state(connectedState->getMachine(), connectedState->getFactory()),
    _connectedState(connectedState)
    { }

    void onEnter() override {}
    void onExit() override {}
    ~connectedSubState() override {
        state::~state();
        delete _connectedState;
        delete _connectedSubStateFactory;
    }

    void switchSubState(connectedSubState* newSubState);

    //const int* //caller cannot modify the content, but it can point to something else: getPointer()->func();
    connectedState * getConnectedState(){ return _connectedState; }
};

#endif