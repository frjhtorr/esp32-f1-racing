#include <Arduino.h>
#include "apwifieeprommode.h"
#include <EEPROM.h>

#include <Firebase_ESP_Client.h>
#include "addons/TokenHelper.h"
#include "addons/RTDBHelper.h"

#define WIFI_SSID "Vera"
#define WIFI_PASSWORD "Suki2003"
#define API_KEY "AIzaSyDPxTqZsg3M3LoAYPMHfkiqQ9fugvOWroc"
#define DATABASE_URL "https://emb-proyecto-default-rtdb.firebaseio.com/"
#define BUZZER_PIN 26
#define LED1_PIN 22
#define LED2_PIN 21
#define LED3_PIN 23


FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

bool signupOK = false;
String carreraId = "";  // Variable para almacenar el ID de la carrera
int maxVuelta = 0;  // Límite de vueltas (se actualizará con el valor de Firebase)

void setup() {
  Serial.begin(115200);   
  intentoconexion("espgroup1", "12341243");        // Iniciar comunicación serie
  pinMode(BUZZER_PIN, OUTPUT);    // Configura el buzzer como salida
  pinMode(LED1_PIN, OUTPUT);      // Configura el pin del LED 1 como salida
  pinMode(LED2_PIN, OUTPUT);      // Configura el pin del LED 2 como salida
  pinMode(LED3_PIN, OUTPUT);      // Configura el pin del LED 3 como salida

  
  // Configuración de Firebase
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;

  // Autenticación
  if (Firebase.signUp(&config, &auth, "", "")) {
    signupOK = true;
    Serial.println("✅ Autenticación Firebase exitosa");
  } 

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  // Solicitar ID de la carrera desde el monitor serial
  Serial.println("Introduce el ID de la carrera:");
  while (Serial.available() == 0) {
    // Espera a que el usuario ingrese el ID
  }
  carreraId = Serial.readString();  // Leer el ID de la carrera desde el monitor serial
  carreraId.trim();  // Eliminar posibles saltos de línea y espacios en blanco

  Serial.print("ID de carrera recibido: ");
  Serial.println(carreraId);
}

// Variable interna para controlar el estado de la secuencia
bool sequenceCompleted = false;

void loop() {
  char path[128];
  snprintf(path, sizeof(path), "/carreras/%s/lights_counter", carreraId.c_str());

  // Leer el valor de lights_counter desde Firebase
  if (Firebase.RTDB.getInt(&fbdo, path)) {
    int lights_counter = fbdo.intData();  // Guardar el valor de lights_counter
    Serial.print("Valor lights_counter: ");
    Serial.println(lights_counter);

    // Si lights_counter es 1 y la secuencia no ha sido completada, inicia la secuencia
    if (lights_counter == 1 && !sequenceCompleted) {
      digitalWrite(LED1_PIN, LOW); // Apaga todos los LEDs antes de iniciar
      digitalWrite(LED2_PIN, LOW);
      digitalWrite(LED3_PIN, LOW);

      for (int i = 0; i < 3; i++) {
        // Enciende el LED correspondiente
        if (i == 0) digitalWrite(LED1_PIN, HIGH);
        if (i == 1) digitalWrite(LED2_PIN, HIGH);
        if (i == 2) digitalWrite(LED3_PIN, HIGH);

        // Genera el pitido
        tone(BUZZER_PIN, 500); // Pitido grave de 500 Hz
        delay(500);            // Duración del pitido
        noTone(BUZZER_PIN);    // Silencio
        delay(700);            // Tiempo entre pitidos
      }

      // Al final de la secuencia, deja los LEDs encendidos
      digitalWrite(LED1_PIN, HIGH);
      digitalWrite(LED2_PIN, HIGH);
      digitalWrite(LED3_PIN, HIGH);

      // Sonido final "pum"
      tone(BUZZER_PIN, 500);   // Tono aún más grave de 500 Hz
      delay(2500);              // Duración del "pum"
      noTone(BUZZER_PIN);      // Apaga el buzzer

      sequenceCompleted = true;  // Marca la secuencia como completada
    }

    // Si lights_counter es 2, apaga los LEDs
    else if (lights_counter == 2) {
      digitalWrite(LED1_PIN, LOW);
      digitalWrite(LED2_PIN, LOW);
      digitalWrite(LED3_PIN, LOW);

      sequenceCompleted = false;  // Resetea la secuencia para permitirla nuevamente cuando lights_counter sea 1
    }
  }
}