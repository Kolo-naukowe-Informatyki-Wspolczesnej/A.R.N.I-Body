#pragma once 
#include <Arduino.h>
#include "AudioFileSourceSD.h"
#include "AudioGeneratorMP3.h"
#include "AudioOutputI2S.h"
#include "config.h"

class AudioPlayer {
    private:
        AudioGeneratorMP3* _mp3 = nullptr;
        AudioFileSourceSD* _file = nullptr;
        AudioOutputI2S* _out = nullptr;
        bool _sdReady = false; 

    public:
        void begin();
        void play(const char* filename = Config::AUDIO_FILE);
        void stop();
        void update();
};