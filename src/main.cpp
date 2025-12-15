#include <Arduino.h>
#include "WiFiManager.hpp"
#include "WebSocketManager.hpp"
unsigned long lastSend = 0;
uint32_t seq =0;

WiFiManager wifi;
WebSocketManager ws;

void setup() {
    Serial.begin(115200);
    delay(500);

    Serial.println("\n=== INICIANDO FIRMWARE AUDIO WIFI ===");

    wifi.begin();
    ws.begin();
}

void loop() {
    unsigned long now = millis();
    if (now - lastSend >=  20){
        lastSend =  now;
        String msg = "{\"seq\":" +  String(seq++) + ",\"V\":42}";
        ws.sendTXT(msg);
    }
    ws.loop();  
    wifi.printStatus(  );
    delay(1000); // Esperar 10 segundos antes de la siguiente actualización
}
