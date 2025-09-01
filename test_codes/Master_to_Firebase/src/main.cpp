#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <Firebase_ESP_Client.h>
#include "addons/TokenHelper.h"
#include "addons/RTDBHelper.h"

// WiFi
//#define WIFI_SSID "Lab. Telematica"
//#define WIFI_PASSWORD "l4bt3l3m4tic@"
#define WIFI_SSID "arcagarz"
#define WIFI_PASSWORD "arturocar"

// Firebase
#define API_KEY "AIzaSyBtFlRCCtZ9u-oRF_HXDYSNwFmLLE5kFpo"
#define DATABASE_URL "https://carreras-f1-default-rtdb.firebaseio.com/"

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;
bool signupOK = false;

// Pines del joystick
#define PIN_JOY_X 35
#define PIN_JOY_Y 34

// MAC del SLAVE
uint8_t receptorMAC[] = {0x8C, 0x4F, 0x00, 0x2F, 0xE1, 0x70};

// Estructura enviada al SLAVE
typedef struct {
  int x;
  int y;
} DatosJoystick;

// Estructura recibida del SLAVE
typedef struct {
  uint8_t sensorState;
} EstadoSensor;

EstadoSensor sensorRecibido;
DatosJoystick joystick;

TaskHandle_t TareaFirebase;
TaskHandle_t TareaJoystick;

void envioDatos(const uint8_t *mac, esp_now_send_status_t status) {
  Serial.print("📤 Envío al SLAVE: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Éxito" : "Fallo");
}

void recibirDatos(const uint8_t *mac, const uint8_t *incomingData, int len) {
  if (len == sizeof(EstadoSensor)) {
    memcpy(&sensorRecibido, incomingData, sizeof(sensorRecibido));
  } else {
    Serial.println("⚠️ Dato recibido con tamaño inesperado.");
  }
}

// Tarea: envía estado del sensor IR a Firebase (cada 1 segundo)
void TareaFirebaseSensorFunc(void *parameter) {
  while (true) {
    if (Firebase.RTDB.setInt(&fbdo, "controles/control1/sensor", 0)) {
      Serial.print("✅ Sensor a Firebase: ");
      Serial.println(sensorRecibido.sensorState ? 1 : 0);
    } else {
      Serial.printf("❌ Error Firebase: %s\n", fbdo.errorReason().c_str());
    }
    //vTaskDelay(pdMS_TO_TICKS(1000));  // Espera de 1 segundo
  }
}

// Tarea: lee joystick y envía por ESP-NOW (cada 1 segundo)
void TareaJoystickEnvio(void *parameter) {
  while (true) {
    joystick.x = analogRead(PIN_JOY_X);
    joystick.y = analogRead(PIN_JOY_Y);
    esp_now_send(receptorMAC, (uint8_t *)&joystick, sizeof(joystick));

    Serial.print("🎮 Joystick enviado → X: ");
    Serial.print(joystick.x);
    Serial.print(" | Y: ");
    Serial.println(joystick.y);

    //vTaskDelay(pdMS_TO_TICKS(1000));  // Espera de 1 segundo
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_JOY_X, INPUT);
  pinMode(PIN_JOY_Y, INPUT);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  if (esp_now_init() != ESP_OK) {
    Serial.println("❌ Error iniciando ESP-NOW");
    return;
  }

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, receptorMAC, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("❌ Error agregando peer");
    return;
  }

  esp_now_register_send_cb(envioDatos);
  esp_now_register_recv_cb(recibirDatos);

  Serial.print("Conectando a WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(1000);
  }
  Serial.println("\n✅ Conectado a WiFi");

  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;

  if (Firebase.signUp(&config, &auth, "", "")) {
    signupOK = true;
    Serial.println("✅ Autenticación Firebase exitosa");
  } else {
    Serial.printf("❌ Error en la autenticación: %s\n", config.signer.signupError.message.c_str());
  }

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  xTaskCreatePinnedToCore(TareaFirebaseSensorFunc, "TareaFirebase", 8192, NULL, 1, &TareaFirebase, 0);
  xTaskCreatePinnedToCore(TareaJoystickEnvio, "TareaJoystick", 2048, NULL, 1, &TareaJoystick, 1);
}

void loop() {
  // vacío
}
