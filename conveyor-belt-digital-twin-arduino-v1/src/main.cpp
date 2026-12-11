#include <Arduino.h>
#include "util/components.h"
#include "timer/millis/conveyorTimerMillis.h"
#include "util/pt.h"

uint32_t frequency = 800000L;

bool onButton1Pressed();
bool onButton2Pressed();

void setClock(uint32_t newFrequency){
    //Wire.setClock(800000L); 
    TWBR = ((F_CPU / newFrequency) - 16) / 2;
}

conveyorTimerMillis ledTimer(500);
conveyorTimerMillis encoderTimer(20);
pt _ptLED;
pt _ptEncoder;
bool showEncoder = false;
static PT_THREAD(onButton1(pt* _pt));
static PT_THREAD(onButton2(pt* _pt));
static PT_THREAD(encoderPrint(pt* _pt));

static PT_THREAD(ledBlink(pt* _pt)){
  
  PT_BEGIN(_pt);
  
  while(true){
    
    PT_YIELD(_pt);
    
    digitalWrite(10, HIGH);

    PT_YIELD(_pt);
    digitalWrite(10, LOW);
    
  }

  PT_END(_pt);
}

void setup() { 
  PT_INIT(&_ptLED);
  PT_INIT(&_ptEncoder);

  TCCR1B = (TCCR1B & 0b11111000) | 0x01;  //check if its can work with low speed and encoder -echk board for low speed. check for dc supplier protection 

  while(!Serial);
  Serial.begin(115200);
  setClock(frequency);
  //ledTimer.startTimer();
  components.componentsInit();
  
  //components.on.setEventFunction(onButton1Pressed);
  //components.off.setEventFunction(onButton2Pressed);
  
  components.on.setEventTask(onButton1);
  components.off.setEventTask(onButton2);

  //digitalWrite(11, LOW);
  //components.off.setEventFunction(onButton1Pressed);
  components.m_led.on(ledType::red);

  encoderTimer.startTimer();
}

void loop() { 
  components.loop();
  /*if(ledTimer.ready()){
    ledBlink(&_ptLED);
  }*/

  if(showEncoder){
    encoderPrint(&_ptEncoder);
  }
}

static PT_THREAD(onButton1(pt* _pt)){
  PT_BEGIN(_pt);
  showEncoder = true;
  components.m_led.on(ledType::green);
  PT_WAIT_THREAD(_pt, components.m_motor._left(
      components.m_motor.getLeftPt(),
      *components.m_motor.getTimer(),
      components.m_motor
  ));

  

  PT_END(_pt);
}


static PT_THREAD(onButton2(pt* _pt)){
  PT_BEGIN(_pt);
  showEncoder = false;
  components.m_led.on(ledType::red);
  components.m_motor.stop();

  PT_END(_pt);
}

static PT_THREAD(encoderPrint(pt* _pt)){
  PT_BEGIN(_pt);

  while (true)
  {
    PT_WAIT_UNTIL(_pt, encoderTimer.ready());
    float rpm = components.encoder.getRPM();
    float smoothRPM = components.encoder.EMAFilter(rpm);
    components.encoder.ReadRawAngle();
    components.encoder.correctAngle();
    
    Serial.print("RawAngle: ");
    Serial.print(components.encoder.rawAngle);
    Serial.print(", DegAngle: ");
    Serial.print(components.encoder.degAngle);
    Serial.print(", CorrectedAngle: ");
    Serial.print(components.encoder.correctedAngle);
    Serial.print(", RPM: ");
    Serial.print(rpm);
    Serial.print(", EMAFilter: ");
    Serial.println(smoothRPM);
  }

  PT_END(_pt);
}

bool onButton1Pressed(){
  components.m_led.on(ledType::green);
  //Serial.print("is init: ");
  //Serial.println(components.m_motor.isInit);
  return components.m_motor.left();
  //digitalWrite(11, HIGH);
  //return true;
}

bool onButton2Pressed(){
  components.m_led.on(ledType::red);
  components.m_motor.stop();
  return true;
}
