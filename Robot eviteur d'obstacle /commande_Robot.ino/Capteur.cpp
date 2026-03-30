#include <Arduino.h>
#include "Capteur.h"

// Constructeur
CapteurUS::CapteurUS(byte Trig, byte Echo)
{
  TRIGGER_PIN = Trig;
  ECHO_PIN = Echo;

  pinMode(TRIGGER_PIN, OUTPUT);
  digitalWrite(TRIGGER_PIN, LOW);   // La broche TRIGGER doit être à LOW au repos

  pinMode(ECHO_PIN, INPUT);
}

// Méthode pour obtenir la distance en millimètres
float CapteurUS::GetValeur()
{
  digitalWrite(TRIGGER_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIGGER_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIGGER_PIN, LOW);

  long measure = pulseIn(ECHO_PIN, HIGH, 30000); // timeout 30ms

 if (measure == 0)
    return 9999;  // distance très grande si rien détecté

  float distance_mm = (measure * 0.343) / 2.0;

  delay(50); // très important pour éviter interférences

  return distance_mm;
}

// Détection d’obstacle selon un seuil en millimètres
bool CapteurUS::PresenceObstacle(float seuil)
{
  if (GetValeur() <= seuil)
  {
    return true;
  }
  else
  {
    return false;
  }
}
