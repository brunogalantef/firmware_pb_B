#ifndef SERVO_SENSOR_H
#define SERVO_SENSOR_H

// Configura o servo. Chamar uma vez no setup().
void ServoSensorInit();

// Define o destino (graus) e a velocidade (ms de espera por grau).
// Não bloqueia: só anota o destino.
void MoverServoSensor(int ang, int atraso);

// Dá os passos necessários. Chamar a cada volta do loop().
void AtualizarServoSensor();

// Posição atual do servo, em graus.
int ServoSensorPosicao();

// true se o servo já chegou ao destino.
bool ServoSensorChegou();

#endif