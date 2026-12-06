#include "motor.h"

Motor::Motor(int pEN, int pIN1, int pIN2) {
  pinoEN = pEN;
  pinoIN1 = pIN1;
  pinoIN2 = pIN2;
}

void Motor::iniciar() {
  pinMode(pinoEN, OUTPUT);
  pinMode(pinoIN1, OUTPUT);
  pinMode(pinoIN2, OUTPUT);
  parar();
}

void Motor::mover(int velocidade) {
  velocidade = constrain(velocidade, -255, 255);

  if (velocidade > 0) {
    digitalWrite(pinoIN1, HIGH);
    digitalWrite(pinoIN2, LOW);
    analogWrite(pinoEN, velocidade);
  }
  else if (velocidade < 0) {
    digitalWrite(pinoIN1, LOW);
    digitalWrite(pinoIN2, HIGH);
    analogWrite(pinoEN, abs(velocidade));
  }
  else {
    parar();
  }
}

void Motor::parar() {
  digitalWrite(pinoIN1, LOW);
  digitalWrite(pinoIN2, LOW);
  analogWrite(pinoEN, 0);
}