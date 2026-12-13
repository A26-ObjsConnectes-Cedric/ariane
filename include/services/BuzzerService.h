#pragma once
#include <Arduino.h>

class BuzzerService
{
private:
    int pin;
    unsigned int frequencyHz;
    bool active;
    unsigned long startedAtMs;
    unsigned long durationMs;

public:
    BuzzerService(int pin, unsigned int frequencyHz);

    void begin();
    bool start(unsigned long durationMs);
    void stop();
    void update();
    bool isActive() const;
};
