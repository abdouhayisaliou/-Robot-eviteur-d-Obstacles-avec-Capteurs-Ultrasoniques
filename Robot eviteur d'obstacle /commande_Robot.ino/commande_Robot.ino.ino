#include "Capteur.h"

// Capteurs
CapteurUS CapDroit(2, 3);
CapteurUS CapCentre(8, 9);
CapteurUS CapGauche(10, 11);

// Seuil
const float SEUIL = 200;

// Moteurs
const int MG1 = 6;
const int MG2 = 7;
const int MD1 = 12;
const int MD2 = 13;

void setup()
{
  Serial.begin(9600);

  pinMode(MG1, OUTPUT);
  pinMode(MG2, OUTPUT);
  pinMode(MD1, OUTPUT);
  pinMode(MD2, OUTPUT);
}

void loop()
{
  bool obstacleDroit  = CapDroit.PresenceObstacle(SEUIL);
  bool obstacleCentre = CapCentre.PresenceObstacle(SEUIL);
  bool obstacleGauche = CapGauche.PresenceObstacle(SEUIL);

  Serial.print("Droit : ");
  Serial.println(obstacleDroit);

  Serial.print("Centre : ");
  Serial.println(obstacleCentre);

  Serial.print("Gauche : ");
  Serial.println(obstacleGauche);

  Serial.println("----------------");
  Serial.println(obstacleDroit*1+obstacleCentre*10+obstacleGauche*100);
  Serial.println("----------------");


  if (obstacleCentre)
  {
    Serial.println("Obstacle devant");

    if (!obstacleGauche)
    {
      Serial.println("Tourner gauche");
      TournerGauche();
    }
    else if (!obstacleDroit)
    {
      Serial.println("Tourner droite");
      TournerDroite();
    }
    else
    {
      Serial.println("Stop");
      Stop();
    }
  }
  else
  {
    Serial.println("Avancer");
    Avancer();
  }

  delay(50);
}

void Avancer()
{
  digitalWrite(MG1, HIGH);
  digitalWrite(MG2, LOW);
  digitalWrite(MD1, HIGH);
  digitalWrite(MD2, LOW);
}

void TournerGauche()
{
  digitalWrite(MG1, LOW);
  digitalWrite(MG2, LOW);
  digitalWrite(MD1, HIGH);
  digitalWrite(MD2, LOW);
}

void TournerDroite()
{
  digitalWrite(MG1, HIGH);
  digitalWrite(MG2, LOW);
  digitalWrite(MD1, LOW);
  digitalWrite(MD2, LOW);
}

void Stop()
{
  digitalWrite(MG1, LOW);
  digitalWrite(MG2, LOW);
  digitalWrite(MD1, LOW);
  digitalWrite(MD2, LOW);
}
