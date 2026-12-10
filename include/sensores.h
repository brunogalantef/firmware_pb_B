#ifndef SENSORES_H
#define SENSORES_H

// ---------- Inicialização e atualização ----------
void SensoresInit();
void AtualizarSensores();   // chamar no loop(); lê cada sensor no seu intervalo (não bloqueante)

// ---------- DHT11 (temperatura e umidade do ar) ----------
bool SensorDHTValido();     // true se a última leitura do DHT11 deu certo
int  SensorTemperatura();   // °C (última leitura válida)
int  SensorUmidade();       // % (última leitura válida)

// ---------- Sensor de solo (HW-080) ----------
// 0% = molhado, 100% = seco (mesma lógica do código original)
float SensorSoloSecura();

// ---------- Debug ----------
void ImprimirSensores();    // imprime tudo no Serial

#endif
