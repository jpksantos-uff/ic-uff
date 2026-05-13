#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>
#include <ir_Midea.h>

const uint16_t kIrLed = 4;  // GPIO 4 (D2) do ESP8266
IRMideaAC ac(kIrLed);       // Controlador Midea (AC em maiúscula!)

void printState() {
  // Exibe o estado atual do ar-condicionado
  Serial.println("Estado do Springer Midea A/C:");
  Serial.printf("  %s\n", ac.toString().c_str());
}

void setup() {
  ac.begin();
  Serial.begin(115200);
  delay(200);

  // Configuração inicial
  Serial.println("\n\n=== Springer Midea A/C Controller ===\n");
  Serial.println("Estado padrão do controle remoto.");
  printState();
  
  Serial.println("\nConfigurando estado inicial...");
  ac.off();
  ac.setFan(kMideaACFanLow);      // Ventilador baixo (AC em maiúscula!)
  ac.setMode(kMideaACCool);       // Modo resfriamento
  ac.setTemp(25);                 // Temperatura 25°C
  ac.setSwing(false);             // Sem oscilação
  ac.send();
  
  printState();
}

void loop() {
  // ========== LIGA O AR-CONDICIONADO ==========
  Serial.println("\n🔴 Ligando ar-condicionado Springer...");
  ac.on();
  ac.send();
  printState();
  delay(15000);  // Aguarda 15 segundos
  
  // ========== AUMENTA TEMPERATURA ==========
  Serial.println("\n🌡️ Aumentando temperatura para 28°C...");
  ac.setTemp(28);
  ac.send();
  printState();
  delay(15000);
  
  // ========== AUMENTA VENTILADOR ==========
  Serial.println("\n💨 Aumentando ventilador para ALTO...");
  ac.setFan(kMideaACFanHigh);
  ac.setSwing(true);  // Ativa oscilação
  ac.send();
  printState();
  delay(15000);
  
  // ========== MODO DRY (SECO) ==========
  Serial.println("\n💧 Mudando para modo DRY (seco)...");
  ac.setMode(kMideaACDry);
  ac.send();
  printState();
  delay(15000);
  
  // ========== VOLTA PARA COOL ==========
  Serial.println("\n❄️ Voltando para modo COOL...");
  ac.setMode(kMideaACCool);
  ac.setFan(kMideaACFanLow);
  ac.setSwing(false);
  ac.send();
  printState();
  delay(15000);
  
  // ========== DESLIGA AR-CONDICIONADO ==========
  Serial.println("\n⚫ Desligando ar-condicionado...");
  ac.off();
  ac.send();
  printState();
  delay(15000);  // Aguarda 15 segundos antes de repetir
}
