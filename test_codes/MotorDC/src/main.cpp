#include <Arduino.h>

// Configuración del pin PWM
const int pwmPin = 4; // Pin GPIO 4
const int pwmFreq = 5000; // Frecuencia PWM en Hz
const int pwmChannel = 0; // Canal PWM
const int pwmResolution = 8; // Resolución PWM en bits (0-255)

// Variables para el control del motor
int dutyCycle = 0; // Ciclo de trabajo inicial (0-255)

void setup() {
  // Configurar el pin PWM
  ledcSetup(pwmChannel, pwmFreq, pwmResolution);
  ledcAttachPin(pwmPin, pwmChannel);

  // Configurar el puerto serie para monitorear
  Serial.begin(115200);
  Serial.println("Motor DC Control - ESP32");
}

void loop() {
  // Incrementar el ciclo de trabajo de 0 a 255 para aumentar la velocidad
  for (dutyCycle = 0; dutyCycle <= 255; dutyCycle += 5) {
    ledcWrite(pwmChannel, dutyCycle);
    Serial.print("Ciclo de trabajo: ");
    Serial.println(dutyCycle);
    delay(100); // Esperar 100 ms
  }

  // Decrementar el ciclo de trabajo de 255 a 0 para disminuir la velocidad
  for (dutyCycle = 255; dutyCycle >= 0; dutyCycle -= 5) {
    ledcWrite(pwmChannel, dutyCycle);
    Serial.print("Ciclo de trabajo: ");
    Serial.println(dutyCycle);
    delay(100); // Esperar 100 ms
  }
}
