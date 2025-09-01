//Carro 1
//Carro

#include <WiFi.h>
#include <esp_wifi.h>
#include <esp_now.h>

// Pin Sensor
#define SENSOR_IR 34

// Dirección MAC del Mando
uint8_t broadcastAddress[] = {0x94, 0x54, 0xC5, 0x76, 0x7F, 0x34}; // <-- MAC del mando

// Estructura de datos
typedef struct struct_joystick {
  int x;
  int y;
} struct_joystick;

typedef struct struct_sensorIR {
  bool sensor;
} struct_sensorIR;

struct_joystick incomingJoystick;
struct_sensorIR mySensor;

esp_now_peer_info_t peerInfo;

//Callback para envío
void OnDataSent(const uint8_t *macAddr, esp_now_send_status_t status) {
  Serial.print("Estado del envío: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Éxito" : "Fallo");
}
// Callback para recepción
void OnDataRecv(const uint8_t * mac, const uint8_t *incomingDataRaw, int len) {
  memcpy(&incomingJoystick, incomingDataRaw, sizeof(incomingJoystick));

  Serial.print("Joystick X: ");
  Serial.print(incomingJoystick.x);
  Serial.print(" | Y: ");
  Serial.println(incomingJoystick.y);
}

// ACTUADORES
//Declaraciones del Motor DC
int pinMotorA = 0;
int pinMotorB = 4;

int freqMotor = 5000;
int resolutionMotor = 8;

int channelMotorA = 0;
int channelMotorB = 4;

TaskHandle_t MotorDC;

//Declaraciones del Servomotor
int PinServo =18;
int freqServo = 50;
int channelServo = 1;
int resolutionServo = 8;
int dutyCycleServo;
TaskHandle_t Servo;

void TareaMotor(void *parameter){
  while (1 == 1) {
  // Obtener el valor del joystick
  int valorJoystick = incomingJoystick.y; // Asumiendo que `datosJoystick.y` está actualizado constantemente
  int dutyCycleMotor = 0;
  String direccion = "+";

  if(valorJoystick >= 1830 && valorJoystick < 2048){
    // Zona muerta: apagar ambos canales
    ledcWrite(channelMotorA, 0);
    ledcWrite(channelMotorB, 0);
  }
  else if(valorJoystick>=2048){
    direccion = "+";
    dutyCycleMotor = map(valorJoystick, 1920, 4095, 0, 255);
    dutyCycleMotor = constrain(dutyCycleMotor, 0, 255);
    digitalWrite(pinMotorB, LOW);
    ledcWrite(channelMotorA, dutyCycleMotor);
    ledcWrite(channelMotorB, 0);  // Apaga el otro canal
  }else{
    direccion = "-";
    dutyCycleMotor = 255 - map(valorJoystick, 0,1830,0,255);
    dutyCycleMotor = constrain(dutyCycleMotor, 0, 255);
    ledcWrite(channelMotorA, 0);  // Apaga el otro canal
    ledcWrite(channelMotorB, dutyCycleMotor);
  }
  // Mostrar el valor en el puerto serie
  /*
  Serial.print(" -> Ciclo de trabajo Motor: ");
  Serial.print(direccion);
  Serial.println(dutyCycleMotor);*/
  delay(100); // Esperar 100 ms
  }
}

// Mapea el valor del joystick (0-4095) al rango de ciclos de trabajo (6% a 28%)
int mapJoystickToDutyCycle(int joystickValue) {
  if (joystickValue >= 1800 && joystickValue<2048 ) {
    return 17;
  }
  return map(joystickValue, 0, 4095, 14, 20);
}

void TareaServo(void *parameter) {
  while (true) {
    // Leer el valor del joystick (simulado aquí como datosJoystick.x)
    int joystickValue = incomingJoystick.x; // Asegúrate de que datosJoystick.x esté definido y actualizado
    int dutyCycle = mapJoystickToDutyCycle(joystickValue);
    // Escribir el duty cycle calculado al canal PWM del servo
    ledcWrite(channelServo, dutyCycle);
    // Depurar la salida
    Serial.print(" -> Ciclo de trabajo Servo: ");
    Serial.println(dutyCycle);
    // Esperar un momento antes de la siguiente actualización
    delay(20); // Ajusta según sea necesario
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  esp_wifi_set_promiscuous(true);                           // Habilita modo promiscuo
  esp_wifi_set_channel(6, WIFI_SECOND_CHAN_NONE);           // Fuerza canal 5
  esp_wifi_set_promiscuous(false);                          // Lo desactiva nuevamente


  if (esp_now_init() != ESP_OK) {
    Serial.println("Error al iniciar ESP-NOW");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);
  esp_now_register_send_cb(OnDataSent);
  
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  //int wifi_channel = WiFi.channel();
  peerInfo.channel = 6;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Fallo al añadir peer");
    return;
  }
  pinMode(SENSOR_IR,INPUT);

  pinMode(pinMotorA, OUTPUT);
  pinMode(pinMotorB, OUTPUT);
  ledcWrite(channelMotorA, 0);
  ledcWrite(channelMotorB, 0);

  // Configurar PWM
  ledcSetup(channelMotorA, freqMotor, resolutionMotor);
  ledcSetup(channelMotorB, freqMotor, resolutionMotor);

  ledcAttachPin(pinMotorA, channelMotorA);
  ledcAttachPin(pinMotorB, channelMotorB);


  ledcSetup(channelServo,freqServo,resolutionServo);
  ledcAttachPin(PinServo,channelServo);
  ledcWrite(channelServo, 17);

  xTaskCreatePinnedToCore(TareaMotor,"MotorDC",2048,NULL,0,&MotorDC,1);
  xTaskCreatePinnedToCore(TareaServo,"Servo",1024,NULL,0,&Servo,1);

}

void loop() {
  // Nada necesario aquí por ahora
  mySensor.sensor = digitalRead(SENSOR_IR);
  esp_now_send(broadcastAddress, (uint8_t *) &mySensor, sizeof(mySensor));
  delay(500); // Ajusta la frecuencia de envío
}
