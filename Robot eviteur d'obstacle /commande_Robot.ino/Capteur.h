#ifndef CapteurUS_h
#define CapteurUS_h
#include "Arduino.h"

 
/// Déclaration de la classe CapteurUS

class CapteurUS
    {
    private:
      byte TRIGGER_PIN;
      byte ECHO_PIN;
      const unsigned long MEASURE_TIMEOUT=2500UL;
      const float SOUND_SPEED=340.0/1000 ;
     
    public:
      CapteurUS(byte Trig, byte echo);

      float GetValeur();
      bool PresenceObstacle(float seuil);
    };

#endif
