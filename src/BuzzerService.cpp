#include "../include/services/BuzzerService.h"

BuzzerService::BuzzerService(int pin, unsigned int frequencyHz)
    : pin(pin),
      frequencyHz(frequencyHz),
      active(false),
      startedAtMs(0),
      durationMs(0)
{
}

void BuzzerService::begin()
{
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
    noTone(pin);
}

bool BuzzerService::start(unsigned long requestedDurationMs)
{
    if (requestedDurationMs == 0 || frequencyHz == 0)
    {
        return false;
    }

    durationMs = requestedDurationMs;
    startedAtMs = millis();
    active = true;

    tone(pin, frequencyHz);

    return true;
}

void BuzzerService::stop()
{
    noTone(pin);
    active = false;
    durationMs = 0;
}

void BuzzerService::update()
{
    if (!active)
    {
        return;
    }

    if (millis() - startedAtMs < durationMs)
    {
        return;
    }

    stop();
}

bool BuzzerService::isActive() const
{
    return active;
}
