#pragma once
#include <Arduino.h>

class AudioInputManager {
public:
    void begin();
    size_t readAudio(int16_t* buffer, size_t samples);
};
