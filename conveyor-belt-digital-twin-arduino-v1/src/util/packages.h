#ifndef PACKAGES_H
#define PACKAGES_H

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

/*
header:
chance for header to have the same 2-byte header → 1/65,536.
this is why i use 2 bytes. so if the computer sees random noise
its been ignored.

handshake:
*/

namespace Packages {
    struct package {
        uint8_t h1 = 0xAA; 
        uint8_t h2 = 0xBB;
        uint8_t data;
        uint16_t crc;
    };
    
    struct handshake : public package {
        uint8_t id;    
    };

    //struct ackPackage : public package {};

    struct echoPackage : public package {
        uint8_t id;
    };


}

#endif