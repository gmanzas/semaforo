#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LEDs carros
#define LED_VERMELHO_CARRO 9
#define LED_AMARELO_CARRO 8
#define LED_VERDE_CARRO 7

// LEDs pedestres
#define LED_VERDE_PEDESTRE 11
#define LED_VERMELHO_PEDESTRE 12

// Botão
#define BOTAO 4

#define LIGADO LOW
#define DESLIGADO HIGH

LiquidCrystal_I2C lcd(0x27, 16, 2);

enum EstadoSemaforo { VERDE_CARRO, AMARELO_CARRO, VERMELHO_CARRO, PEDESTRE };
EstadoSemaforo estado = VERDE_CARRO;

unsigned long tempoAnterior = 0;
unsigned long intervalo = 5000;
bool pedidoPedestre = false;

void setup() {
  pinMode(LED_VERMELHO_CARRO, OUTPUT);
  pinMode(LED_AMARELO_CARRO, OUTPUT);
  pinMode(LED_VERDE_CARRO, OUTPUT);
  pinMode(LED_VERDE_PEDESTRE, OUTPUT);
  pinMode(LED_VERMELHO_PEDESTRE, OUTPUT);
  pinMode(BOTAO, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Semaforo");
  lcd.setCursor(0,1);
  lcd.print("by G. Manzotti");
  delay(3000);
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Pedestre: PARE");

  digitalWrite(LED_VERMELHO_PEDESTRE, LIGADO);
  digitalWrite(LED_VERDE_PEDESTRE, DESLIGADO);
}

void loop() {
  // --- Leitura do botão SEM travar ---
  if (digitalRead(BOTAO) == LOW) {
    pedidoPedestre = true;
  }

  unsigned long agora = millis();

  switch (estado) {
    case VERDE_CARRO:
      digitalWrite(LED_VERDE_CARRO, LIGADO);
      digitalWrite(LED_AMARELO_CARRO, DESLIGADO);
      digitalWrite(LED_VERMELHO_CARRO, DESLIGADO);
      digitalWrite(LED_VERMELHO_PEDESTRE, LIGADO);
      digitalWrite(LED_VERDE_PEDESTRE, DESLIGADO);

      lcd.setCursor(0,1);
      lcd.print("Carro: VERDE   ");

      if (agora - tempoAnterior >= intervalo) {
        estado = AMARELO_CARRO;
        tempoAnterior = agora;
        intervalo = 3000;
      }
      break;

    case AMARELO_CARRO:
      digitalWrite(LED_VERDE_CARRO, DESLIGADO);
      digitalWrite(LED_AMARELO_CARRO, LIGADO);
      digitalWrite(LED_VERMELHO_CARRO, DESLIGADO);

      lcd.setCursor(0,1);
      lcd.print("Carro: AMARELO ");

      if (agora - tempoAnterior >= intervalo) {
        estado = VERMELHO_CARRO;
        tempoAnterior = agora;
        intervalo = 3000;
      }
      break;

    case VERMELHO_CARRO:
      digitalWrite(LED_VERDE_CARRO, DESLIGADO);
      digitalWrite(LED_AMARELO_CARRO, DESLIGADO);
      digitalWrite(LED_VERMELHO_CARRO, LIGADO);

      lcd.setCursor(0,1);
      lcd.print("Carro: VERMELHO");

      if (pedidoPedestre) {
        estado = PEDESTRE;
        tempoAnterior = agora;
        intervalo = 5000;
        pedidoPedestre = false;
      } else if (agora - tempoAnterior >= intervalo) {
        estado = VERDE_CARRO;
        tempoAnterior = agora;
        intervalo = 5000;
      }
      break;

    case PEDESTRE:
      digitalWrite(LED_VERMELHO_CARRO, LIGADO);
      digitalWrite(LED_VERDE_PEDESTRE, LIGADO);
      digitalWrite(LED_VERMELHO_PEDESTRE, DESLIGADO);

      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Travessia");
      lcd.setCursor(0,1);
      lcd.print("Solicitada");
      delay(2000);
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Pedestre: ANDAR");
      delay(4000);


      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Pedestre: PARE");
      
      if (agora - tempoAnterior >= intervalo) {
        // pisca verde do pedestre
        for (int i=0; i<6; i++) {
          digitalWrite(LED_VERMELHO_PEDESTRE, !digitalRead(LED_VERMELHO_PEDESTRE));
          digitalWrite(LED_VERDE_PEDESTRE, DESLIGADO);
          delay(300); // piscar pode travar sem problema
          digitalWrite(LED_VERMELHO_PEDESTRE, !digitalRead(LED_VERMELHO_PEDESTRE));
          delay(300);
        }
        
        digitalWrite(LED_VERDE_PEDESTRE, DESLIGADO);
        digitalWrite(LED_VERMELHO_PEDESTRE, LIGADO);


        estado = VERDE_CARRO;
        tempoAnterior = agora;
        intervalo = 8000;
      }
      break;
  }
}