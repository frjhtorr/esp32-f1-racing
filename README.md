# 🏎️ Sistema de Carreras F1 con ESP32  

Proyecto de **sistemas embebidos** para implementar una pista de carreras estilo Fórmula 1 con carros a control remoto, utilizando **ESP32**, **Firebase Realtime Database** y un **dashboard web**.  
El sistema permite **control inalámbrico, cronometraje de vueltas y visualización en tiempo real**, integrando ESP-NOW, WiFi y FreeRTOS para lograr desempeño en tiempo real.  

---

## 📌 Descripción General  
El proyecto implementa una pista con **dos carros de competencia** controlados por joysticks y sensores de sector:  

- **ESP32 Mando (Master):** Lee el joystick y envía datos por ESP-NOW.  
- **ESP32 Carro (Slave):** Recibe comandos, controla motores DC y servo de dirección, y reporta sensores.  
- **Integración con Firebase:** Registra tiempos de sectores, vueltas y estados de carrera en tiempo real.  
- **Dashboard Web:** Muestra el progreso de la carrera, tabla de posiciones y determina al ganador.  

La arquitectura es modular:  
- `/test_codes` → pruebas unitarias y prototipos.  
- `/embebed_codes` → código final dividido por carro, mando y pista.  
- `/dashboard` → aplicación web conectada a Firebase.  

---

## ✨ Características  
- Comunicación **ESP-NOW bidireccional** entre mando y carro.  
- **WiFi + Firebase** para almacenar y consultar datos en tiempo real.  
- **Sensores IR** para detección de sectores y cálculo de tiempos.  
- **Multitarea con FreeRTOS** para control concurrente de motores y sensores.  
- **Dashboard web** con resultados, vueltas y ganador.  
- Estructura organizada para facilitar pruebas y despliegue final.  

---

## 📦 Dependencias  
### Hardware  
- 2× ESP32 DevKitC / NodeMCU-32S  
- Sensores IR para sectores  
- Motores DC con puente H (driver)  
- Servo motor (dirección)  
- Buzzer + LEDs (luces de salida y alertas)  

### Software  
- [PlatformIO](https://docs.platformio.org/en/latest/) con soporte para ESP32  
- [Firebase ESP Client](https://github.com/mobizt/Firebase-ESP-Client)  
- Proyecto en **Firebase Realtime Database**  
- HTML, CSS y JavaScript (para el dashboard, recomendado Firebase Hosting)  

---

## ⚙️ Instalación  
Clonar el repositorio:  
```bash
git clone https://github.com/frjhtorr/esp32-f1-racing.git
cd esp32-f1-racing
```

Cargar el firmware desde `/embebed_codes` en los ESP32 (mandos y carros).  
Usar `/test_codes` para validar módulos individuales (motores, ESP-NOW, Firebase, etc.).  

Para el dashboard:  
```bash
cd dashboard/carreras-F1_database
firebase deploy
```

---

## 🚀 Uso  
1. Encender mandos, carros y sensores de la pista.  
2. Inicializar en Firebase el estado de carrera (`esperando → iniciando → en proceso`).  
3. Controlar los carros con los joysticks.  
4. Los sensores IR actualizan sectores y vueltas en Firebase.  
5. El dashboard muestra resultados en vivo y redirige a `winner.html` al finalizar.  

---

## 📂 Estructura del Repositorio  
```
F1/
 ├── test_codes/             # Pruebas unitarias (ESP-NOW, FreeRTOS, Firebase, Motores)
 │   ├── Datos_to_Firebase/
 │   ├── FreeRTOS_Servo_MotorDC/
 │   ├── Joystick/
 │   ├── Master_ESPNOW/
 │   ├── Slave_ESPNOW/
 │   └── ...
 │
 ├── embebed_codes/          # Código final embebido
 │   ├── Carro1/
 │   ├── Carro2/
 │   ├── Mando1/
 │   ├── Mando2/
 │   ├── MacAddress/
 │   └── Pista_APWifi/
 │
 ├── dashboard/              # Dashboard web + Firebase
 │   └── carreras-F1_database/
 │
 └── README.md
```

---

## 🧠 Componentes Clave  
- **Carro1/Carro2** → Firmware final para cada carro.  
- **Mando1/Mando2** → Firmware de mandos joystick.  
- **Pista_APWifi** → Control de luces de salida, buzzer y conexión WiFi.  
- **Dashboard** → Visualización en tiempo real de la carrera.  

---

## 👨‍💻 Autores  
Proyecto desarrollado como parte de **Sistemas Embebidos & IoT – ESPOL**.  
**Desarrollador:** 
- Arturo Carrera Garzozi
- Freddy Torres Morales
