#ifndef CONVEYORENCODER_H
#define CONVEYORENCODER_H 

#include <Arduino.h>
#include <Wire.h>

class conveyorEncoder
{
private:
    unsigned long _lastTime;
    int _lastPosition;
    const unsigned int _sampleInterval = 100;

public:

    //as5600:
    //PPR: 4096
    
    //           total encoder pulse in 1s * 60
    //  RPM = -------------------------------------
    //        encoder ppr * time interval (seconds)

    const float RAW_TO_DEGREES = 360.0 / 4096;
    uint8_t magnetStatus = 0;
    uint16_t rawAngle;
    float degAngle;
    uint16_t LSB;
    uint16_t MSB;    
    int quadrantNumber = 1;
    int previousQuadrantNumber = 1;
    float numberOfTurns = 0;
    float correctedAngle = 0;
    float startAngle = 0;
    float totalAngle = 0;
    float previousTotalAngle = 0;
    float encoderTimer = 0;
    
    float rpm = 0;   
    float smoothedRPM = 0;
    float alpha = 0.15; //decreasing the alfa cuse the measurement to be more stable but with higher response time
    
    conveyorEncoder();
    ~conveyorEncoder();

    void ReadRawAngle();
    void CheckForMagnet();
    void CheckQuadrant();
    void correctAngle();
    int getRPM();
    void init();
    float EMAFilter(float RPM);

};

conveyorEncoder::conveyorEncoder()
{
}

conveyorEncoder::~conveyorEncoder()
{
}

void conveyorEncoder::init(){
    CheckForMagnet();
    ReadRawAngle();
    startAngle = degAngle;
    correctAngle();
    _lastPosition = correctedAngle;

}

float conveyorEncoder::EMAFilter(float RPM){
    int newRPM = (alpha * RPM) + ((1.0-alpha) * smoothedRPM); 
    smoothedRPM = newRPM;
    return newRPM;
}

int conveyorEncoder::getRPM(){
    //unsigned long currentTime = millis();

    //if(currentTime - _lastTime >= _sampleInterval){

        
        int deltaTime = _sampleInterval; //for simplicity
        ReadRawAngle();
        correctAngle();
        int currentPosition = correctedAngle;
        int deltaDegree = currentPosition - _lastPosition;
        if(deltaDegree < -180)
        {
            deltaDegree += 360;
        }else if(deltaDegree > 180){
            deltaDegree -= 360;
        }
        rpm = ((float) deltaDegree/360) * (60000.0 / (float)deltaTime);
        //_lastTime = currentTime;
        _lastPosition = currentPosition;
    //}
    return rpm;
}

void conveyorEncoder::ReadRawAngle(){
    //HIGH|HIGH SHIFT|LOW: 1101|110100000000|110111110000, Raw Angle: 3568, 110111110000, Raw Angle & 0x0FFF: 3568, 110111110000, Deg Angle: 313.59
    //wire.read() -> return uint8_t 8 bits -> 0 - 255 (int)
    //reading two bytes like 0x0C and reaquesting 2 will give 0x0C and 0x0D (Wire.requestFrom(0x36, 2)) reading 2 not 1
    Wire.beginTransmission(0x36);
    Wire.write(0x0C);
    Wire.endTransmission();
    Wire.requestFrom(0x36, 2);
    while (Wire.available() == 0);
    rawAngle = Wire.read();
    
    //What is happening here is the following: The variable is being 
    //shifted by 8 bits to the left:
    //Initial value: 00000000|00001111 (word = 16 bits or 2 bytes)
    //Left shifting by eight bits: 00001111|00000000 so, the high byte is filled in

    //Serial.print("HIGH|HIGH SHIFT|LOW: ");
    //Serial.print(rawAngle, BIN);
    
    rawAngle <<= 8;
    
    //Serial.print("|");
    //Serial.print(rawAngle, BIN);

    //Finally, we combine (bitwise OR) the two numbers:
    //High: 00001111|00000000
    //Low:  00000000|00001111
    //      -----------------
    //H|L:  00001111|00001111

    //while (Wire.available() == 0); 
    //uint8_t lowTest = Wire.read();
    
    rawAngle += Wire.read(); //working
    //rawAngle = rawAngle | lowTest;
    //Serial.print("|");
    //Serial.print(rawAngle, BIN); //lowTest
    
    //Serial.print(", Raw Angle: ");
    //Serial.print(rawAngle);
    //Serial.print(", ");
    //Serial.print(rawAngle, BIN);
    
    rawAngle &= 0x0FFF;

    //Serial.print(", Raw Angle & 0x0FFF: ");
    //Serial.print(rawAngle);
    //Serial.print(", ");
    //Serial.print(rawAngle, BIN);

    degAngle =rawAngle*RAW_TO_DEGREES; //raw angle

    //Serial.print(", Deg Angle: ");
    //Serial.println(degAngle);

    //not working dont know why
    /*
    Wire.beginTransmission(0x36);
    Wire.write(0x0D);
    Wire.endTransmission();
    Wire.requestFrom(0x36, 1);

    while (Wire.available() == 0)
    MSB = Wire.read();
    
    
    Wire.beginTransmission(0x36);
    Wire.write(0x0C);
    Wire.endTransmission();
    Wire.requestFrom(0x36, 1);

    while (Wire.available() == 0)
    LSB = Wire.read();
     
    //Serial.print(MSB, BIN);
    //Serial.print("|");
    //Serial.println(LSB, BIN);
    
    MSB = MSB << 8;

    //Finally, we combine (bitwise OR) the two numbers:
    //High: 00001111|00000000
    //Low:  00000000|00001111
    //      -----------------
    //H|L:  00001111|00001111

    rawAngle = MSB | LSB;
    //Serial.print(", ");
    Serial.print("Raw angle: ");
    Serial.print(rawAngle);
    Serial.print(", ");
    Serial.print(rawAngle, BIN);
    int angle = rawAngle * RAW_TO_DEGREES;
    Serial.print(", ");
    Serial.print("angle: ");
    Serial.print(angle);
    Serial.print(", ");
    Serial.println(angle, BIN);*/
}

void conveyorEncoder::CheckForMagnet(){
    while((magnetStatus & 32) != 32){
        
        magnetStatus = 0;
        Wire.beginTransmission(0x36);
        Wire.write(0x0B);
        Wire.endTransmission();
        Wire.requestFrom(0x36, 1);

        while(Wire.available() == 0);
        magnetStatus = Wire.read();
        
        Serial.print("Magnet Status: ");
        Serial.print(magnetStatus, BIN);
        Serial.print(", & 0x20:  ");
        Serial.println(magnetStatus & 0x20, BIN);

        digitalWrite(11, HIGH);
        delay(10);
        digitalWrite(11, LOW);
        delay(10);
    }

    Serial.println("Magnet found!");
}

void conveyorEncoder::CheckQuadrant(){

    //  (2) 90 - 180  | (1) 0 - 90  
    //  -----------------------------
    //  (3) 180 - 270 | (4) 270 - 360

    
}

void conveyorEncoder::correctAngle(){
    //normalize the angle so it will not be below 0.
    correctedAngle = degAngle - startAngle;
    if(correctedAngle < 0){
        correctedAngle = correctedAngle + 360;
    }
}



#endif
