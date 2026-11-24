#include "audio_player.h"
#include <SPI.h>
#include <SD.h>

void AudioPlayer::begin() {
    SPI.begin(Config::PIN_SD_SCK, Config::PIN_SD_MISO, Config::PIN_SD_MOSI, Config::PIN_SD_CS);

    if (SD.begin(Config::PIN_SD_CS)) {
        _sdReady = true;
        Serial.println("SD card ready");
    } else {
        Serial.println("ERROR: SD card not detected");
    }

    _out = new AudioOutputI2S();
    _out->SetPinout(Config::PIN_I2S_BCLK, Config::PIN_I2S_LRC, Config::PIN_I2S_DIN);
    _out->SetGain(Config::AUDIO_GAIN);
    _mp3 = new AudioGeneratorMP3();
}

void AudioPlayer::play(const char* filename) {
    if (!_sdReady) {
        Serial.println("No SD card - skipping audio");
        return;
    }

    if (!_mp3 || !_out) return;

    stop();

    _file = new AudioFileSourceSD(filename);

    if (_file->isOpen()) {
        _mp3->begin(_file, _out);
    } else {
        Serial.printf("ERROR: Audio file %s not found\n", filename);
        delete _file;
        _file = nullptr;
    }
}

void AudioPlayer::stop() {
    if (_mp3 && _mp3->isRunning()) _mp3->stop();

    if (_file) {
        delete _file;
        _file = nullptr;
    }
}

void AudioPlayer::update() {
    if (_mp3 && _mp3->isRunning()) {
        if (!_mp3->loop()) stop();
    }
}