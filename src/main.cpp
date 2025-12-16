#include <Arduino.h>
#include "WiFiManager.hpp"
#include "WebSocketManager.hpp"
#include "AudioInputManager.hpp"

WiFiManager wifi;
WebSocketManager ws;
AudioInputManager audio;

int16_t audioBuffer[256];

unsigned long lastStatus = 0;
uint32_t seq = 0;

void setup() {
    Serial.begin(115200);
    delay(500);

    Serial.println("\n=== INICIANDO FIRMWARE AUDIO WIFI ===");

    wifi.begin();
    ws.begin();
    audio.begin();
}

void loop() {
    ws.loop();
    static uint32_t phase = 0;

    for (int i = 0; i < 256; i++) {
        audioBuffer[i] = 2000 * sin(2 * PI * phase / 64);
        phase++;
    }

    ws.sendAudioFrame((uint8_t*)audioBuffer, 256 * sizeof(int16_t));
    delay(10);
 //   size_t samples = audio.readAudio(audioBuffer, 256);
   // if (samples > 0) {
     //   ws.sendAudioFrame((uint8_t*)audioBuffer, samples * sizeof(int16_t));
    //}

    unsigned long now = millis();
    if (now - lastStatus >= 1000) {
        lastStatus = now;

        String msg = "{\"seq\":" + String(seq++) + ",\"V\":42}";
        ws.sendTXT(msg);

        wifi.printStatus();
    }
}
