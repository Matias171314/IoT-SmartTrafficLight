#ifndef ESP32_UTILS_HPP
#define ESP32_UTILS_HPP

#include <WiFi.h>

// ========================== FUNCIONES WIFI ==========================
void setup_wifi() {
  Serial.print("[SISTEMA]\tConectando a ");
  // ssid y password son constantes de config.h
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n[SISTEMA]\tWiFi conectado.");
  Serial.print("\t\tDirección IP: ");
  Serial.println(WiFi.localIP());
}

#endif // ESP32_UTILS_HPP