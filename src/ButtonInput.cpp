#include "../include/inputs/ButtonInput.h"

ButtonInput::ButtonInput(String name,
                         uint8_t button1Pin,
                         uint8_t button2Pin,
                         int pressedLevel,
                         unsigned long minIntervalMs)
    : name(name),
      pressedLevel(pressedLevel),
      minIntervalMs(minIntervalMs),
      lastEventMs(0),
      hasSentEvent(false),
      eventPending(false),
      pendingButton(0),
      pendingTimestampMs(0)
{
    pins[0] = button1Pin;
    pins[1] = button2Pin;
    previouslyPressed[0] = false;
    previouslyPressed[1] = false;
}

void ButtonInput::begin()
{
    for (int i = 0; i < 2; i++)
    {
        
        pinMode(pins[i], INPUT);

        // État initial : un bouton déjà enfoncé au démarrage ne génère
        // pas d'événement.
        previouslyPressed[i] = isPressed(i);
    }
}

bool ButtonInput::isPressed(int index) const
{
    return digitalRead(pins[index]) == pressedLevel;
}

bool ButtonInput::intervalElapsed(unsigned long nowMs) const
{
    return !hasSentEvent || (nowMs - lastEventMs) >= minIntervalMs;
}

bool ButtonInput::available()
{
    if (eventPending)
    {
        return true;
    }

    const unsigned long nowMs = millis();

    for (int i = 0; i < 2; i++)
    {
        const bool pressed = isPressed(i);
        const bool newPress = pressed && !previouslyPressed[i];

        // On mémorise toujours l'état courant : un appui maintenu ne sera
        // plus vu comme un nouveau front.
        previouslyPressed[i] = pressed;

        if (newPress && !eventPending && intervalElapsed(nowMs))
        {
            pendingButton = i + 1;
            pendingTimestampMs = nowMs;
            lastEventMs = nowMs;
            hasSentEvent = true;
            eventPending = true;
        }
    }

    return eventPending;
}

SensorData ButtonInput::read()
{
    eventPending = false;

    return SensorData(
        "button",
        "button",
        static_cast<float>(pendingButton),
        "",
        pendingTimestampMs);
}

String ButtonInput::getName() const
{
    return name;
}
