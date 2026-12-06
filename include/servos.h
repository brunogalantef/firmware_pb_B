#ifndef SERVOS_H
#define SERVOS_H

// ---------- Servo do sensor ----------
void ServoSensorInit();
void MoverServoSensor(int ang, int atraso);   // atraso = ms por grau
void AtualizarServoSensor();
int  ServoSensorPosicao();
bool ServoSensorChegou();

// ---------- Braço (2 servos) ----------
// Índice 0 = bigServo, índice 1 = miniServoGarra
void BracoInit();

// Cada servo com sua velocidade
void MoverBraco(int ang1, int ang2, int atraso1, int atraso2);

// Mesma velocidade para os dois
void MoverBraco(int ang1, int ang2, int atraso);

// Move só um servo, sem mexer no alvo do outro
void MoverServoBraco(int indice, int ang, int atraso);

void AtualizarBraco();
int  BracoPosicao(int indice);
bool BracoServoChegou(int indice);
bool BracoChegou();   // true quando os dois chegaram

// ---------- Conveniência ----------
// Atualiza o servo do sensor e o braço
void AtualizarServos();

#endif