#include <WiFi.h>
#include <PubSubClient.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#include "config.h" 
#include "ESP32_Utils.hpp"
#include "ESP32_Utils_MQTT.hpp"
#include "MQTT.hpp"
#include "TrafficLight_Functions.h"

// ========================== CONFIGURACIÓN OLED ==========================
// Los #defines están en config.h, el objeto se declara aquí
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Objetos de red (usados en NetworkUtils.hpp y MQTT.hpp)
WiFiClient espClient;
PubSubClient client(espClient);

// ====================== VARIABLES Y OBJETOS GLOBALES ======================
// Variables de estado
bool carDetected = false;
bool pedestrianWaiting = false;
int brillo = 255;
String currentState = "INIT";
unsigned long lastPress = 0;
unsigned long lastCarDetection = 0;


// El prototipo del callback es necesario aquí, aunque su implementación está en MQTT.hpp
void callback(char* topic, byte* message, unsigned int length);

// ========================== SETUP ==========================
void setup() {
  Serial.begin(115200);

  // Configuración inicial de pines
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(PIR_PIN, INPUT);

  Wire.begin(21, 22);
  Wire.setClock(100000);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("[ERROR]\tPantalla OLED sin conexión");
    while (true);
  }

  // Inicialización de la comunicación, usando las funciones de las cabeceras
  setup_wifi();             // De ESP32_Utils.hpp
  init_mqtt_connection();   // De ESP32_Utils_MQTT.hpp
  client.setCallback(callback); // De MQTT.hpp

  mostrarInicio(); // De TrafficLight_Functions.h
  Serial.println("[SISTEMA]\tSistema Semáforo IoT inicializado correctamente");
}

// ========================== LOOP ==========================
void loop() {
  if (!client.connected()) reconnect(); // De ESP32_Utils_MQTT.hpp
  client.loop(); // Mantiene la comunicación y el procesamiento de callback

  // Lógica de sensores y estados
  actualizarBrillo();             // De TrafficLight_Functions.h
  carDetected = digitalRead(PIR_PIN);
  pedestrianWaiting = leerBoton();  // De TrafficLight_Functions.h

  // Ciclos del semáforo
  cicloVerde();
  cicloAmarillo();
  cicloRojo();
}