#ifndef MQTT_HPP
#define MQTT_HPP

#include <ArduinoJson.h>
#include <PubSubClient.h>

// Declaración de objetos y variables globales
extern PubSubClient client;
extern bool pedestrianWaiting;
extern int brillo;

// Declaración de funciones que se usan aquí (implementadas en TrafficLight_Functions.h)
void cicloRojo();

// ========================== CALLBACK MQTT ==========================
void callback(char* topic, byte* message, unsigned int length) {
  Serial.print("[MQTT]\tMensaje recibido en [");
  Serial.print(topic);
  Serial.print("]: ");
  
  String msg;
  for (int i = 0; i < length; i++) {
    msg += (char)message[i];
  }
  Serial.println(msg);

  // Lógica de comandos
  if (msg == "forzar_rojo") {
    Serial.println("[MQTT]\tComando remoto: Forzar rojo inmediato");
    cicloRojo(); // Llama a la función definida en TrafficLight_Functions.h
  } else if (msg == "modo_nocturno") {
    Serial.println("[MQTT]\tActivando modo nocturno (bajo brillo)");
    brillo = 80; // Modifica la variable global
  }
}

// ========================== MQTT JSON ==========================
void enviarEstadoMQTT(const String& estado, int cicloActual, bool cambioEstado) {
  StaticJsonDocument<512> doc;

  // Identificación general
  doc["sensor_id"] = "TL_0341";
  doc["sensor_type"] = "traffic_light";
  doc["street_id"] = "ST_0341";
  // Fecha/hora
  char timestamp[30];
  snprintf(timestamp, sizeof(timestamp), "2025-11-05T%02d:%02d:%02dZ",
           (millis() / 3600000) % 24, (millis() / 60000) % 60, (millis() / 1000) % 60);
  doc["timestamp"] = timestamp;

  // Ubicación
  JsonObject loc = doc.createNestedObject("location");
  loc["latitude"] = 40.3862396;
  loc["longitude"] = -3.7107605;
  loc["district"] = "Arganzuela";
  loc["neighborhood"] = "La Chopera";

  // Datos específicos del semáforo
  JsonObject data = doc.createNestedObject("data");
  data["current_state"] = estado;
  data["cycle_position_seconds"] = (millis() / 1000) % 60;
  data["time_remaining_seconds"] = (estado == "GREEN") ?
    15 : (estado == "YELLOW" ? 3 : 10);
  data["cycle_duration_seconds"] = greenTime / 1000 + yellowTime / 1000 + redTime / 1000;
  data["traffic_light_type"] = "mixed_vehicle_pedestrian";
  data["circulation_direction"] = "unidirectional";
  data["pedestrian_waiting"] = pedestrianWaiting;
  data["pedestrian_button_pressed"] = pedestrianWaiting;
  data["malfunction_detected"] = false;
  data["cycle_count"] = cicloActual;
  data["state_changed"] = cambioEstado;

  char lastChange[30];
  snprintf(lastChange, sizeof(lastChange), "2025-11-05T%02d:%02d:%02dZ",
           (millis() / 3600000) % 24, (millis() / 60000) % 60, (millis() / 1000) % 60);
  data["last_state_change"] = lastChange;

  // Enviar por MQTT
  char buffer[600];
  size_t n = serializeJson(doc, buffer);
  client.publish(mqtt_topic_pub, (const uint8_t*)buffer, n, true);
  Serial.print("[JSON]JSON Enviado -> ");
  Serial.println(buffer);
}

#endif // MQTT_HPP