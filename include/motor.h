#ifndef MOTOR_H
#define MOTOR_H

#include <Arduino.h>

class Motor {
  private:
    int pinoEN;
    int pinoIN1;
    int pinoIN2;

  public:
    Motor(int pEN, int pIN1, int pIN2);
    void iniciar();
    void mover(int velocidade);   // -255 a 255 (sinal define o sentido)
    void parar();
};

#endif