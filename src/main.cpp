#include <Arduino.h>
#include "pinos.h"

// Teste do sensor de solo (HW-080): imprime o valor bruto, a tensao e a secura em %
// a cada 1 s. Usa analogRead direto no pino, sem passar pelo modulo sensores.

const int AMOSTRAS = 10;

void setup() {
  Serial.begin(115200);
  pinMode(pinSolo, INPUT);
  Serial.println("Teste do sensor de solo iniciado");
}

void loop() {
  long soma = 0;
  for (int i = 0; i < AMOSTRAS; i++) {
    soma += analogRead(pinSolo);
  }
  float bruto = soma / (float)AMOSTRAS;        // 0 a 4095
  float tensao = (bruto / 4095.0) * 3.3;       // aproximado
  float secura = (bruto / 4095.0) * 100.0;     // 0% = molhado, 100% = seco

  Serial.print("Bruto: ");
  Serial.print(bruto, 0);
  Serial.print(" | Tensao: ");
  Serial.print(tensao, 2);
  Serial.print(" V | Secura: ");
  Serial.print(secura, 1);
  Serial.println(" %");

  delay(1000);
}