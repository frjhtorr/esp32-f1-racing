#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

// Pines del Joystick
int vrx = 34; // ADC 3
int vry = 35; // ADC 0

// Variables para almacenar los valores
int valueX = 0;
int valueY = 0;

// Dirección MAC del receptor ESP32 (reemplaza por la correcta)
uint8_t receptorMAC[] = {0x8C, 0x4F, 0x00, 0x2F, 0xE1, 0x70};

// Estructura para enviar datos
typedef struct {
  int x;
  int y;
} DatosJoystick;

DatosJoystick datosJoystick;

// Callback para confirmar el envío
void envioDatos(const uint8_t *mac, esp_now_send_status_t status) {
  Serial.print("Estado del envío: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Éxito" : "Fallo");
}

void setup() {
  Serial.begin(115200);

  // Configuración de pines del Joystick
  pinMode(vrx, INPUT);
  pinMode(vry, INPUT);
  analogSetAttenuation(ADC_11db);

  // Configuración WiFi para ESP-NOW
  WiFi.mode(WIFI_STA); // Modo Station
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error iniciando ESP-NOW");
    return;
  }

  // Registrar el receptor
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, receptorMAC, 6); // Copiar dirección MAC del receptor
  peerInfo.channel = 0;                       // Canal por defecto
  peerInfo.encrypt = false;                   // Sin cifrado
  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Error agregando peer");
    return;
  }

  // Registrar callback de envío
  esp_now_register_send_cb(envioDatos);
}

void loop() {
  // Leer valores del Joystick
  valueX = analogRead(vrx);
  valueY = analogRead(vry);

  // Actualizar estructura de datos
  datosJoystick.x = valueX;
  datosJoystick.y = valueY;

  // Enviar datos al receptor
  esp_err_t result = esp_now_send(receptorMAC, (uint8_t *)&datosJoystick, sizeof(datosJoystick));
  if (result == ESP_OK) {
    Serial.println("Datos enviados exitosamente");
  } else {
    Serial.println("Error enviando datos");
  }

  // Mostrar valores en Serial
  Serial.print("X= ");
  Serial.print(valueX);
  Serial.print(" Y= ");
  Serial.println(valueY);

  delay(50); // Enviar cada segundo
}
