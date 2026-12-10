#ifndef LCD_H
#define LCD_H

// Display LCD 16x2 com módulo I2C (pinos sdaLCD / sclLCD em pinos.h)

void LCDInit();

// Roda a sequência de telas SEM bloquear. Chamar no loop().
// Sequência (repete em ciclo):
//   intro "Bulbaw Tech" -> rolagem -> pisca -> temp/umidade -> solo
void LCDAtualizar();

#endif