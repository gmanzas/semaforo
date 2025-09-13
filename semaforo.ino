#define LED_VERMELHO 9
#define LED_AMARELO 8
#define LED_VERDE 7

#define LIGADO LOW
#define DESLIGADO HIGH

void setup() {
  
pinMode(LED_VERMELHO, OUTPUT);
pinMode(LED_AMARELO, OUTPUT);
pinMode(LED_VERDE, OUTPUT);  

}

void loop() {

digitalWrite(LED_VERDE, LIGADO);
digitalWrite(LED_AMARELO, DESLIGADO);
digitalWrite(LED_VERMELHO, DESLIGADO);
delay(5000);
digitalWrite(LED_VERDE, DESLIGADO);
digitalWrite(LED_AMARELO, LIGADO);
digitalWrite(LED_VERMELHO, DESLIGADO);
delay(3000);
digitalWrite(LED_VERDE, DESLIGADO);
digitalWrite(LED_AMARELO, DESLIGADO);
digitalWrite(LED_VERMELHO, LIGADO);
delay(3000);

}