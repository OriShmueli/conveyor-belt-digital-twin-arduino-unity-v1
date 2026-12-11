#ifndef COMMUNICATIONHANDLER
#define COMMUNICATIONHANDLER

#include "event_system/eventSystem.h"
#include "util/packages.h"
#include "util/pt.h"

class communicationHandler
{
private:
    Packages::package* _lastPackage = nullptr;
public:
    communicationHandler();
    ~communicationHandler();

    //TODO: create communication events
    static PT_THREAD(handleHandShake(Packages::handshakePackage *p, eventHandler e));
    static PT_THREAD(handleACK(Packages::ackPackage *p, eventHandler e));
    static PT_THREAD(timeOut(eventHandler e));
    static PT_THREAD(waitingForConnection(eventHandler *onConnectionEvent));
    static PT_THREAD(sendLastPackage());
    static PT_THREAD(sendPackage(Packages::package *newPackage));
    static PT_THREAD(echo());

};

communicationHandler::communicationHandler()
{
}

communicationHandler::~communicationHandler()
{
}

#endif