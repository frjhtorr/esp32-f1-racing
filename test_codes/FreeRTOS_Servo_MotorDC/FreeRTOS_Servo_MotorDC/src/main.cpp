#include <Arduino.h>
//Declaraciones del MotorDC
int pinMotor = 4;
int freqMotor = 5000;
int channelMotor = 0;
int resolutionMotor = 8;
int dutyCycleMotor = 0;
TaskHandle_t MotorDC;

//Declaraciones del ServoMotor
int PinServo =18;
int freqServo = 50;
int channelServo = 1;
int resolutionServo = 8;
int dutyCycleServo;
TaskHandle_t Servo;

int dutyCycle = 0;
// Mapear duty cycle al rango de 5% a 30%
int mapAngleToDutyCycle(int angle) {
  return map(angle, 0, 180, 6, 28);
}

void TareaMotor(void *parameter){
  while(1==1){
    // Incrementar el ciclo de trabajo de 0 a 255 para aumentar la velocidad
  for (dutyCycleMotor = 0; dutyCycleMotor <= 255; dutyCycleMotor += 5) {
    ledcWrite(channelMotor, dutyCycleMotor);
    Serial.print("Ciclo de trabajo: ");
    Serial.println(dutyCycleMotor);
    delay(100); // Esperar 100 ms
  }

  // Decrementar el ciclo de trabajo de 255 a 0 para disminuir la velocidad
  for (dutyCycleMotor = 255; dutyCycleMotor >= 0; dutyCycleMotor -= 5) {
    ledcWrite(channelMotor, dutyCycleMotor);
    Serial.print("Ciclo de trabajo: ");
    Serial.println(dutyCycleMotor);
    delay(100); // Esperar 100 ms
  }
  }
  
}

void TareaServo(void *parameter){
  while(1==1){
// Barrido de 0 a 180 grados
  for (int angle = 0; angle <= 180; angle += 5) {
    int dutyCycle = mapAngleToDutyCycle(angle);
    ledcWrite(channelServo, dutyCycle);
    Serial.print("Ángulo: ");
    Serial.print(angle);
    Serial.print(" -> Ciclo de trabajo: ");
    Serial.println(dutyCycle);
    delay(20);
  }
  // Barrido de 180 a 0 grados
  for (int angle = 180; angle >= 0; angle -= 5) {
    int dutyCycle = mapAngleToDutyCycle(angle);
    ledcWrite(channelServo, dutyCycle);
    Serial.print("Ángulo: ");
    Serial.print(angle);
    Serial.print(" -> Ciclo de trabajo: ");
    Serial.println(dutyCycle);
    delay(20);
  }
  }
  
}

void setup() {
  Serial.begin(115200);
  ledcSetup(channelMotor,freqMotor,resolutionMotor);
  ledcAttachPin(pinMotor,channelMotor);

  ledcSetup(channelServo,freqServo,resolutionServo);
  ledcAttachPin(PinServo,channelServo);

  xTaskCreatePinnedToCore(TareaMotor,"MotorDC",1024,NULL,1,&MotorDC,0);
  xTaskCreatePinnedToCore(TareaServo,"Servo",1024,NULL,1,&Servo,1);
}

void loop() {
 Serial.println("Proceso en Core#: " +String(xPortGetCoreID()));
 delay(1000); 
}

