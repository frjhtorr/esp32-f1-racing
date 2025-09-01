//Mando 2
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>

#include <Firebase_ESP_Client.h>
#include "addons/TokenHelper.h"
#include "addons/RTDBHelper.h"

// === Credenciales WiFi ===
#define WIFI_SSID "Reed"
#define WIFI_PASSWORD "12345678"
// === Firebase ===
#define Web_API_KEY "AIzaSyBtFlRCCtZ9u-oRF_HXDYSNwFmLLE5kFpo"
#define DATABASE_URL "https://carreras-f1-default-rtdb.firebaseio.com/"

// === Objetos de Firebase ===
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

bool signupOK = false;
int lastSensorValue = -1;

// Pines del joystick
#define JOY_X 39  // ADC1_0
#define JOY_Y 36  // ADC1_3

// Dirección MAC del Carro
uint8_t broadcastAddress[] = {0x8C, 0x4F, 0x00, 0x2F, 0xA8, 0x60};

// Estructuras
typedef struct struct_joystick {
  int x;
  int y;
} struct_joystick;

typedef struct struct_sensorIR {
  bool sensor;
} struct_sensorIR;

struct_joystick myJoystick;
struct_sensorIR incomingSensor;

esp_now_peer_info_t peerInfo;

// Variables extra
String estadoCarrera = "";
bool penalty = false;

// Callbacks
void OnDataSent(const uint8_t *macAddr, esp_now_send_status_t status) {
  Serial.print("Estado del envío: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Éxito" : "Fallo");
}

void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&incomingSensor, incomingData, sizeof(incomingSensor));
  Serial.print("Sensor IR recibido: ");
  Serial.println(incomingSensor.sensor);
}

void setup() {
  Serial.begin(115200);
  delay(100);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("🔌 Conectando a WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ Conectado a WiFi");
  Serial.print("Canal WiFi: ");
  Serial.println(WiFi.channel());
  WiFi.mode(WIFI_AP_STA);

  // Firebase
  config.api_key = Web_API_KEY;
  config.database_url = DATABASE_URL;

  if (Firebase.signUp(&config, &auth, "", "")) {
    signupOK = true;
    Serial.println("✅ Autenticación Firebase exitosa");
  } else {
    Serial.printf("❌ Error en autenticación: %s\n", config.signer.signupError.message.c_str());
  }

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  // ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("❌ Error al iniciar ESP-NOW");
    return;
  }

  esp_now_register_send_cb(OnDataSent);
  esp_now_register_recv_cb(esp_now_recv_cb_t(OnDataRecv));

  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  //int wifi_channel = WiFi.channel();
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("❌ Fallo al añadir peer");
    return;
  }

  analogSetAttenuation(ADC_11db);
}

// Reemplaza todo tu loop() por esto:
void loop() {
  if (!signupOK) return;

  // Leer el estado actual de la carrera
  if (Firebase.RTDB.getString(&fbdo, "/carrera_actual/estado")) {
    if (fbdo.dataType() == "string") {
      estadoCarrera = fbdo.stringData();
    }
  } else {
    Serial.printf("❌ Error leyendo estado: %s\n", fbdo.errorReason().c_str());
  }

  // Lectura de joystick
  int valorX = analogRead(JOY_X);
  int valorY = analogRead(JOY_Y);

  if (estadoCarrera == "iniciando") {
    myJoystick.x = valorX;
    myJoystick.y = 2040;
    penalty = (valorY > 2048);
    if (penalty) Serial.println("🚨 Penalty detectado (joystick Y > 2048)");
  }
  else if (estadoCarrera == "en proceso") {
    myJoystick.x = valorX;
    myJoystick.y = valorY;
  }
  else { // esperando o terminada u otros
    myJoystick.x = 2040;
    myJoystick.y = 2040;
    // opcional: evitar que quede en true si se reinicia
  }

  // Enviar por ESP-NOW
  esp_now_send(broadcastAddress, (uint8_t *)&myJoystick, sizeof(myJoystick));

  // Solo sube sensor y penalty si está en estado "en proceso"
  if (estadoCarrera == "en proceso") {
    // Subir sensor solo si cambia
    int sensorValue = incomingSensor.sensor;
    if (sensorValue != lastSensorValue) {
      Serial.printf("📤 Sensor IR cambió a: %d\n", sensorValue);

      if (Firebase.RTDB.setInt(&fbdo, "/controles/control2/sensor", sensorValue)) {
        Serial.println("✅ Estado enviado a Firebase");
      } else {
        Serial.printf("❌ Error al enviar sensor: %s\n", fbdo.errorReason().c_str());
      }

      lastSensorValue = sensorValue;
    }
  }
  if(estadoCarrera == "iniciando" && penalty){
    // Subir penalty siempre (o puedes agregar control de cambios si quieres optimizar)
    if (!Firebase.RTDB.setInt(&fbdo, "/carrera_actual/pilotos/piloto2/penalty", penalty ? 1 : 0)) {
      Serial.printf("❌ Error al enviar penalty: %s\n", fbdo.errorReason().c_str());
    }
  }
  if(estadoCarrera == "terminada"){
    penalty = false;
    if (!Firebase.RTDB.setInt(&fbdo, "/carrera_actual/pilotos/piloto2/penalty", penalty ? 1 : 0)) {
      Serial.printf("❌ Error al enviar penalty: %s\n", fbdo.errorReason().c_str());
    }
  }

  delay(100);
}


