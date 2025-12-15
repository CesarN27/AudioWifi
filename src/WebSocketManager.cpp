#include "WebSocketManager.hpp"
WebSocketManager::WebSocketManager()  : webSocket(81) {}  // Puerto 81 para no chocar con nada
void WebSocketManager::begin() {
    webSocket.begin();

    webSocket.onEvent([](uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
        if (type == WStype_CONNECTED) {
            Serial.println("[WS] Cliente conectado");
        }
        if (type == WStype_DISCONNECTED) {
            Serial.println("[WS] Cliente desconectado");
        }
        if (type == WStype_TEXT) {
            Serial.println("[WS] BIN (En realidad es texto xdd)len = ");
            Serial.println(length);
        }
        if (type == WStype_BIN) {
            Serial.println("[WS] BIN len = ");
            Serial.println(length);
        }
    });
}
void WebSocketManager::loop() {
    webSocket.loop();
}
void WebSocketManager::sendTXT(const String& msg) {
    webSocket.broadcastTXT(msg);
}
void WebSocketManager::sendAudioFrame(const uint8_t *data, size_t len)
{
    webSocket.broadcastBIN(data, len);
    webSocket.loop();
}