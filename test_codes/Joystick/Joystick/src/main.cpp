#include <Arduino.h>

//Definiciones del Joystick
int vrx = 39; //ADC 3
int vry = 36; //ADC 0

int valueX = 0;
int valueY = 0;

void setup() {
  Serial.begin(115200);
  pinMode(vrx,INPUT);
  pinMode(vry,INPUT);
  analogSetAttenuation(ADC_11db);

}

void loop() {
  valueX = analogRead(vrx);
  valueY = analogRead(vry);
  Serial.print("X= "); Serial.print(valueX);
  Serial.print("Y= "); Serial.println(valueY);
  delay(1000);
}
