#include <WiFi.h>
#include <esp_now.h>

//-----------------------ESP NOW
// Estructura para recibir los datos del joystick
typedef struct {
  int x;
  int y;
} DatosJoystick;
DatosJoystick datosJoystick;

// Callback para manejar datos recibidos
void OnDataRecv(const uint8_t *mac, const uint8_t *incomingData, int len) {
  memcpy(&datosJoystick, incomingData, sizeof(datosJoystick));
 /* Serial.println("Datos recibidos:");

  // Imprimir valores X e Y del joystick
  Serial.print("X: ");
  Serial.println(datosJoystick.x);
  Serial.print("Y: ");
  Serial.println(datosJoystick.y);*/
}
//-----------------------Sensor
int pinSensor = 34;

//-----------------------Actuadores
//Declaraciones del MotorDC
int pinMotorA = 4;
int pinMotorB = 0;
int freqMotor = 5000;
int channelMotorA = 0;
int channelMotorB = 1;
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

void TareaMotor(void *parameter){
  while (1 == 1) {
  // Obtener el valor del joystick
  int valorJoystick = datosJoystick.y; // Asumiendo que `datosJoystick.y` está actualizado constantemente
   int duty = 0;
  if(valorJoystick>=2048){
    duty = map(valorJoystick, 2048, 4095, 0, 255);
  }else{
    duty = 0;
  }
  dutyCycleMotor = constrain(dutyCycleMotor, 0, 255);
  ledcWrite(channelMotorA, duty);
  //ledcWrite(channelMotorB, 0);


  /*    
  if (valorJoystick > 2048) {
      // Avance: mapeo 2048→4095 a 0→255
      int duty = map(valorJoystick, 2048, 4095, 0, 255);
      ledcWrite(channelMotorA, duty);
      ledcWrite(channelMotorB, 0);
    }
    else if (valorJoystick < 2048) {
      // Retroceso: mapeo 0→2048 a 255→0
      int duty = map(valorJoystick, 0, 2048, 255, 0);
      ledcWrite(channelMotorA, 0);
      ledcWrite(channelMotorB, duty);
    }
    else {
      // Punto muerto
      ledcWrite(channelMotorA, 0);
      ledcWrite(channelMotorB, 0);
    }*/

  delay(100); // Esperar 100 ms
}

}

// Mapea el valor del joystick (0-4095) al rango de ciclos de trabajo (6% a 28%)
int mapJoystickToDutyCycle(int joystickValue) {
  return map(joystickValue, 0, 4095, 6, 28);
}

void TareaServo(void *parameter) {
  while (true) {
    // Leer el valor del joystick (simulado aquí como datosJoystick.x)
    int joystickValue = datosJoystick.x; // Asegúrate de que datosJoystick.x esté definido y actualizado
    int dutyCycle = mapJoystickToDutyCycle(joystickValue);

    // Escribir el duty cycle calculado al canal PWM del servo
    ledcWrite(channelServo, dutyCycle);

    // Depurar la salida
    /*Serial.print(" -> Ciclo de trabajo Servo: ");
    Serial.println(dutyCycle);*/

    // Esperar un momento antes de la siguiente actualización
    delay(20); // Ajusta según sea necesario
  }
}

void setup(){
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);  // Configurar ESP32 en modo Station

  // Inicializar ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error iniciando ESP-NOW");
    return;
  }

  // Registrar la función de recepción
  esp_now_register_recv_cb(OnDataRecv);
  Serial.println("Receptor ESP-NOW listo");

  pinMode(pinSensor,INPUT);

  ledcSetup(channelMotorA,freqMotor,resolutionMotor);
  ledcAttachPin(pinMotorA,channelMotorA);
  //ledcSetup(channelMotorB,freqMotor,resolutionMotor);
  //ledcAttachPin(pinMotorB,channelMotorB);
  

  ledcSetup(channelServo,freqServo,resolutionServo);
  ledcAttachPin(PinServo,channelServo);

  xTaskCreatePinnedToCore(TareaMotor,"MotorDC",1024,NULL,1,&MotorDC,1);
  xTaskCreatePinnedToCore(TareaServo,"Servo",1024,NULL,1,&Servo,1);


}

void loop(){
  bool estado_Sensor = digitalRead(pinSensor);
  Serial.print("Estado: "); Serial.println(estado_Sensor);
  int valorJoystick2 = datosJoystick.y;
  Serial.print("Joystik: "); Serial.println(valorJoystick2);
  delay(1000);
}