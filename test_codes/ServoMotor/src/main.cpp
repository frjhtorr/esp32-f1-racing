#include <Arduino.h>

int servo =18;
int pwmFreq = 50;
int pwmChannel = 1;
int pwmResolution = 8;

int dutyCycle = 0;
// Mapear duty cycle al rango de 5% a 30%
int mapAngleToDutyCycle(int angle) {
  return map(angle, 0, 180, 6, 28);
}

void setup() {
 pinMode (servo, OUTPUT);
 ledcSetup(pwmChannel, pwmFreq, pwmResolution);
 ledcAttachPin(servo,pwmChannel);
 Serial.begin(115200);
}

void loop() {

/*Código Base
 //  {==[=======> (180°) <=======]==}
 for (int Hz =0; Hz < 50 ;Hz++){      // repetimos la instruccion 50 veces
digitalWrite (servo,HIGH); 
delayMicroseconds(2300);               // llevamos a 180°
digitalWrite (servo,LOW);
delay(18);
Serial.println(Hz);
 }*/
delay(2000);                         // retardo
// Barrido de 0 a 180 grados
  for (int angle = 0; angle <= 180; angle += 5) {
    int dutyCycle = mapAngleToDutyCycle(angle);
    ledcWrite(pwmChannel, dutyCycle);
    Serial.print("Ángulo: ");
    Serial.print(angle);
    Serial.print(" -> Ciclo de trabajo: ");
    Serial.println(dutyCycle);
    delay(20);
  }
/*
  // Barrido de 180 a 0 grados
  for (int angle = 180; angle >= 0; angle -= 5) {
    int dutyCycle = mapAngleToDutyCycle(angle);
    ledcWrite(pwmChannel, dutyCycle);
    Serial.print("Ángulo: ");
    Serial.print(angle);
    Serial.print(" -> Ciclo de trabajo: ");
    Serial.println(dutyCycle);
    delay(20);
  }*/

  // Demostración de valores exactos
  int dutyCycle = mapAngleToDutyCycle(0);   // 0 grados
  ledcWrite(pwmChannel, dutyCycle);
  delay(1000);


  dutyCycle = mapAngleToDutyCycle(90);      // 90 grados
  ledcWrite(pwmChannel, dutyCycle);
  delay(1000);

  dutyCycle = mapAngleToDutyCycle(180);     // 180 grados
  ledcWrite(pwmChannel, dutyCycle);
  delay(1000);

  dutyCycle = mapAngleToDutyCycle(0);   // 0 grados
  ledcWrite(pwmChannel, dutyCycle);
  delay(500);

}
