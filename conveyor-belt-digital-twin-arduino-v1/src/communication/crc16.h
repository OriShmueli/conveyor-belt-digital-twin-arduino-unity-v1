#ifndef CRC16
#define CRC16

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

class crc16
{
private:
    
public:
    crc16();
    ~crc16();

    uint16_t generateCrc16Checksum(uint8_t *data, int size);
    void createPacket(uint8_t *data, int size);
    bool verifyData(uint8_t *data, int size);
    
};

crc16::crc16()
{
}

crc16::~crc16()
{
}

#endif