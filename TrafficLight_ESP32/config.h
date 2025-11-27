#ifndef CONFIG_H
#define CONFIG_H

// ========================== PINES ==========================
#define LED_GREEN 23
#define LED_YELLOW 19
#define LED_RED 18
#define BUZZER 4
#define BUTTON_PIN 5
#define PIR_PIN 15
#define LDR_PIN 34

#define SCREEN_WIDTH 128 // Están definidos en config.h
#define SCREEN_HEIGHT 64 // Están definidos en config.h

// ========================== TIEMPOS (ms) ==========================
unsigned long greenTime = 15000;
unsigned long yellowTime = 3000;
unsigned long redTime = 12000;
unsigned long shortenMargin = 4000;
unsigned long extendMargin = 5000;
unsigned long carDetectedDuringRed = 6000;

// ========================== CONFIG WIFI + MQTT ==========================
// WIFI Settings
const char* ssid = "DUNIAHALL";
const char* password = "Curas2729";

// MQTT Settings
const char* mqtt_server = "192.168.1.142";
const int mqtt_port = 1883;
const char* mqtt_user = "ubicua";
const char* mqtt_pass = "ubicua1234";
const char* mqtt_topic_pub = "esp32/semaforoIoT/enviar";
const char* mqtt_topic_sub = "esp32/semaforoIoT/#";

#endif // CONFIG_H