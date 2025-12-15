#include "WiFiManager.hpp"
#include <WiFi.h>
void WiFiManager::begin() {
    WiFi.mode(WIFI_AP_STA);

    const char* apSSID = "CesarPhones";
    const char* apPASS = "12345678";
    WiFi.softAP(apSSID, apPASS);

    Serial.println("\n[AP MODE] Red creada:");
    Serial.print("SSID: "); Serial.println(apSSID);
    Serial.print("PASS: "); Serial.println(apPASS);
    Serial.print("IP Local (AP): ");
    Serial.println(WiFi.softAPIP());

    const char* staSSID = "INFINITUM01AE";
    const char* staPASS = "eFKnFu2VqA";

    WiFi.begin(staSSID, staPASS);

    Serial.print("\n[STA MODE] Conectando a la red: ");
    Serial.println(staSSID);

    uint8_t intentos = 0;
    while (WiFi.status() != WL_CONNECTED && intentos < 20) {
        delay(300);
        Serial.print(".");
        intentos++;
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\n[STA CONNECTED]");
        Serial.print("IP doméstica: ");
        Serial.println(WiFi.localIP());
    } else {
        Serial.println("\n[STA ERROR] No se pudo conectar.");
    }
}

void WiFiManager::printStatus() {
    Serial.println("---------- ESTADO WIFI ----------");
    Serial.print("AP IP: ");
    Serial.println(WiFi.softAPIP());

    Serial.print("STA IP: ");
    Serial.println(WiFi.localIP());

    Serial.print("Estado STA: ");
    Serial.println(WiFi.status() == WL_CONNECTED ? "Conectado" : "Desconectado");
    Serial.println("----------------------------------\n");
}
