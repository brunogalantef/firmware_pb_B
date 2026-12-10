#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "lcd.h"
#include "sensores.h"
#include "pinos.h"

// Endereço I2C do módulo do display (os mais comuns são 0x27 e 0x3F)
static const uint8_t LCD_ENDERECO = 0x27;
static const uint8_t LCD_COLUNAS = 16;
static const uint8_t LCD_LINHAS = 2;

// Código do símbolo de grau (°) na ROM padrão do HD44780
static const uint8_t SIMBOLO_GRAU = 223;

static LiquidCrystal_I2C lcd(LCD_ENDERECO, LCD_COLUNAS, LCD_LINHAS);

// ---------- Máquina de estados da sequência de telas ----------

enum EstadoLCD {
  TELA_INTRO,      // "Bulbaw Tech" parado (3 s)
  ROLA_ESQUERDA,   // 4 passos de 100 ms
  ROLA_DIREITA,    // 4 passos de 100 ms
  PAUSA,           // 1 s
  PISCA,           // 3x apaga/acende (800 ms cada)
  TELA_DHT,        // temperatura e umidade (10 s)
  TELA_SOLO        // secura do solo (5 s)
};

static EstadoLCD estado = TELA_INTRO;
static int passo = 0;
static unsigned long ultimoTempo = 0;     // quando entrou no estado / fez o último passo
static unsigned long ultimoRefresh = 0;   // para atualizar os valores nas telas de dados

// ---------- Desenho das telas ----------

static void DesenharIntro() {
  lcd.clear();
  lcd.setCursor(6, 0);
  lcd.print("Bulbaw");
  lcd.setCursor(7, 1);
  lcd.print("Tech");
}

// Os espaços no fim apagam sobras de valores anteriores (sem precisar de clear)
static void DesenharDHT() {
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  if (SensorDHTValido()) lcd.print(SensorTemperatura());
  else lcd.print("--");
  lcd.write(SIMBOLO_GRAU);
  lcd.print("C    ");

  lcd.setCursor(0, 1);
  lcd.print("Umid: ");
  if (SensorDHTValido()) lcd.print(SensorUmidade());
  else lcd.print("--");
  lcd.print("%    ");
}

static void DesenharSolo() {
  lcd.setCursor(0, 0);
  lcd.print("Sec: ");
  lcd.print(SensorSoloSecura(), 1);
  lcd.print("%    ");
}

// ---------- Troca de estado ----------

static void EntrarEstado(EstadoLCD novo) {
  estado = novo;
  passo = 0;
  ultimoTempo = millis();
  ultimoRefresh = ultimoTempo;

  switch (novo) {
    case TELA_INTRO:
      lcd.display();
      DesenharIntro();
      break;
    case PISCA:
      lcd.noDisplay();   // primeiro passo do pisca: apaga
      break;
    case TELA_DHT:
      lcd.display();
      lcd.clear();
      DesenharDHT();
      break;
    case TELA_SOLO:
      lcd.clear();
      DesenharSolo();
      break;
    default:
      break;
  }
}

// ---------- API pública ----------

void LCDInit() {
  Wire.begin(sdaLCD, sclLCD);
  lcd.init();
  lcd.backlight();
  lcd.clear();

  EntrarEstado(TELA_INTRO);
}

void LCDAtualizar() {
  unsigned long agora = millis();
  unsigned long decorrido = agora - ultimoTempo;

  switch (estado) {

    case TELA_INTRO:
      if (decorrido >= 3000) EntrarEstado(ROLA_ESQUERDA);
      break;

    case ROLA_ESQUERDA:
      if (decorrido >= 100) {
        ultimoTempo = agora;
        lcd.scrollDisplayLeft();
        if (++passo >= 4) EntrarEstado(ROLA_DIREITA);
      }
      break;

    case ROLA_DIREITA:
      if (decorrido >= 100) {
        ultimoTempo = agora;
        lcd.scrollDisplayRight();
        if (++passo >= 4) EntrarEstado(PAUSA);
      }
      break;

    case PAUSA:
      if (decorrido >= 1000) EntrarEstado(PISCA);
      break;

    case PISCA:
      if (decorrido >= 800) {
        ultimoTempo = agora;
        passo++;
        if (passo >= 6) {
          EntrarEstado(TELA_DHT);
        } else if (passo % 2 == 1) {
          lcd.display();     // passos ímpares: acende
        } else {
          lcd.noDisplay();   // passos pares: apaga
        }
      }
      break;

    case TELA_DHT:
      if (decorrido >= 10000) {
        EntrarEstado(TELA_SOLO);
      } else if (agora - ultimoRefresh >= 1000) {
        ultimoRefresh = agora;
        DesenharDHT();
      }
      break;

    case TELA_SOLO:
      if (decorrido >= 5000) {
        EntrarEstado(TELA_INTRO);
      } else if (agora - ultimoRefresh >= 1000) {
        ultimoRefresh = agora;
        DesenharSolo();
      }
      break;
  }
}