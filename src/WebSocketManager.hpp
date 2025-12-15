#pragma once
#include <WebSocketsServer.h>

class WebSocketManager {
public:
    WebSocketManager();
    void begin();
    void loop();
    void sendTXT(String& msg);
    void sendAudioFrame(const uint8_t* data, size_t len);
private:
    WebSocketsServer webSocket;
};
