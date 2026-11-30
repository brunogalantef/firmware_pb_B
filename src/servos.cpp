#include <Arduino.h>
#include <ESP32Servo.h>
#include "servos.h"
#include "pinos.h"

// Estado de um servo com movimento não bloqueante
struct ServoSuave {
  Servo servo;
  int posAtual = 90;
  int alvo = 90;
  int atraso = 15;              // ms por grau
  unsigned long ultimoPasso = 0;
};

// Variáveis privadas deste arquivo
static ServoSuave servoSensor;
static ServoSuave braco[2];

// Dá um passo de 1 grau em direção ao alvo, respeitando o atraso
static void AtualizarUm(ServoSuave &s) {
  if (millis() - s.ultimoPasso < (unsigned long)s.atraso) return;
  s.ultimoPasso = millis();

  if (s.posAtual < s.alvo) {
    s.posAtual++;
  } else if (s.posAtual > s.alvo) {
    s.posAtual--;
  } else {
    return;   // já está no alvo, não precisa escrever de novo
  }

  s.servo.write(s.posAtual);
}

// ---------- Servo do sensor ----------

void ServoSensorInit() {
  servoSensor.servo.attach(miniServoVinha);
  servoSensor.servo.write(servoSensor.posAtual);
}

void MoverServoSensor(int ang, int atraso) {
  servoSensor.alvo = constrain(ang, 0, 180);   // evita ângulos fora da faixa
  servoSensor.atraso = atraso;
}

void AtualizarServoSensor() {
  AtualizarUm(servoSensor);
}

int ServoSensorPosicao() {
  return servoSensor.posAtual;
}

bool ServoSensorChegou() {
  return servoSensor.posAtual == servoSensor.alvo;
}

// ---------- Braço (2 servos) ----------

void BracoInit() {
  braco[0].servo.attach(bigServo);
  braco[1].servo.attach(miniServoGarra);

  for (int i = 0; i < 2; i++) {
    braco[i].servo.write(braco[i].posAtual);
  }
}

void MoverServoBraco(int indice, int ang, int atraso) {
  if (indice < 0 || indice > 1) return;   // índice inválido
  braco[indice].alvo = constrain(ang, 0, 180);
  braco[indice].atraso = atraso;
}

void MoverBraco(int ang1, int ang2, int atraso1, int atraso2) {
  MoverServoBraco(0, ang1, atraso1);
  MoverServoBraco(1, ang2, atraso2);
}

void MoverBraco(int ang1, int ang2, int atraso) {
  MoverBraco(ang1, ang2, atraso, atraso);
}

void AtualizarBraco() {
  AtualizarUm(braco[0]);
  AtualizarUm(braco[1]);
}

int BracoPosicao(int indice) {
  if (indice < 0 || indice > 1) return -1;
  return braco[indice].posAtual;
}

bool BracoServoChegou(int indice) {
  if (indice < 0 || indice > 1) return false;
  return braco[indice].posAtual == braco[indice].alvo;
}

bool BracoChegou() {
  return BracoServoChegou(0) && BracoServoChegou(1);
}

// ---------- Atualiza tudo de uma vez ----------

void AtualizarServos() {
  AtualizarServoSensor();
  AtualizarBraco();
}