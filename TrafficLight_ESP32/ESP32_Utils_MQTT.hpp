#ifndef ESP32_UTILS_MQTT_HPP
#define ESP32_UTILS_MQTT_HPP

#include <PubSubClient.h>

// Declaración de objetos globales (definidos en el .ino principal)
extern PubSubClient client;
// Las constantes vienen de config.h

// ========================== RECONEXIÓN MQTT ==========================
void reconnect() {
  while (!client.connected()) {
    Serial.print("[SISTEMA]\tConectando a broker MQTT ...");
    if (client.connect("ESP32_Semaforo", mqtt_user, mqtt_pass)) { 
      Serial.println("[SISTEMA]\tConectado con broker MQTT");
      // Se suscribe al topic de comandos definido en config.h
      client.subscribe(mqtt_topic_sub); 
    } else {
      Serial.print("\n[ERROR]\tError rc=");
      Serial.print(client.state());
      Serial.println(" Reintentando en 5s ...");
      delay(5000);
    }
  }
}

void init_mqtt_connection() {
    // mqtt_server y mqtt_port vienen de config.h
    client.setServer(mqtt_server, mqtt_port); 
    // La función callback se asignará en el setup() de main.ino
}

#endif // ESP32_UTILS_MQTT_HPP