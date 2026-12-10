#include <Arduino.h>
#include <DHT11.h>
#include "sensores.h"
#include "pinos.h"

// Intervalos entre leituras (o DHT11 não aceita leituras mais rápidas que ~1 s)
static const unsigned long INTERVALO_DHT  = 2000;
static const unsigned long INTERVALO_SOLO = 1000;

// Quantas leituras analógicas são médias em cada medida do solo
static const int AMOSTRAS_SOLO = 10;

// Variáveis privadas deste arquivo
static DHT11 *dht11 = nullptr;   // criado no Init (evita mexer em pino antes do setup)

static int   temperatura = 0;
static int   umidade = 0;
static int   erroDHT = 0;        // 0 = ok
static bool  dhtValido = false;
static float secura = 0.0;

static unsigned long ultimaLeituraDHT = 0;
static unsigned long ultimaLeituraSolo = 0;

// ---------- Leituras internas ----------

static void LerDHT() {
  int t = 0;
  int h = 0;
  int resultado = dht11->readTemperatureHumidity(t, h);

  if (resultado == 0) {
    temperatura = t;
    umidade = h;
    dhtValido = true;
    erroDHT = 0;
  } else {
    dhtValido = false;           // mantém os últimos valores bons, mas avisa que falhou
    erroDHT = resultado;
  }
}

static void LerSolo() {
  long soma = 0;
  for (int i = 0; i < AMOSTRAS_SOLO; i++) {
    soma += analogRead(pinSolo);
  }
  float media = soma / (float)AMOSTRAS_SOLO;
  secura = (media / 4095.0) * 100.0;   // ADC de 12 bits do ESP32
}

// ---------- API pública ----------

void SensoresInit() {
  dht11 = new DHT11(pinDHT);
  pinMode(pinSolo, INPUT);

  // Primeira leitura já na inicialização
  LerDHT();
  LerSolo();

  unsigned long agora = millis();
  ultimaLeituraDHT = agora;
  ultimaLeituraSolo = agora;
}

void AtualizarSensores() {
  unsigned long agora = millis();

  if (agora - ultimaLeituraDHT >= INTERVALO_DHT) {
    ultimaLeituraDHT = agora;
    LerDHT();
  }

  if (agora - ultimaLeituraSolo >= INTERVALO_SOLO) {
    ultimaLeituraSolo = agora;
    LerSolo();
  }
}

bool SensorDHTValido() {
  return dhtValido;
}

int SensorTemperatura() {
  return temperatura;
}

int SensorUmidade() {
  return umidade;
}

float SensorSoloSecura() {
  return secura;
}

void ImprimirSensores() {
  if (dhtValido) {
    Serial.print("Temperatura: ");
    Serial.print(temperatura);
    Serial.println(" C");

    Serial.print("Umidade: ");
    Serial.print(umidade);
    Serial.println("%");
  } else {
    Serial.println(DHT11::getErrorString(erroDHT));
  }

  Serial.print("Secura do solo: ");
  Serial.print(secura, 1);
  Serial.println("%");
}