#pragma once
#include <Arduino.h>

class StatusLedTask
{
private:
    int pin;
    bool state;
    unsigned long lastToggleMs;
    unsigned long intervalMs;

public:
    StatusLedTask(int pin, unsigned long intervalMs);

    void begin();
    void update();
};