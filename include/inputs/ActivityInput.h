#pragma once

#include <Arduino.h>
#include "../interfaces/IInputSource.h"
#include "../models/ActivityMeasurement.h"

// Mesure l'activité d'un utilisateur à partir d'un bouton physique.

class ActivityInput : public IInputSource
{
private:
    String name;
    uint8_t pin;
    int pressedLevel;
    unsigned long windowMs;
    unsigned long debounceMs;

    bool previouslyPressed;
    unsigned long lastPressMs;
    bool hasPress;

    int count;
    unsigned long windowStartMs;

    bool measurementReady;
    ActivityMeasurement lastMeasurement;

    bool isPressed() const;
    void countPress(unsigned long nowMs);
    void closeWindowIfElapsed(unsigned long nowMs);

public:
    ActivityInput(String name,
                  uint8_t pin,
                  int pressedLevel,
                  unsigned long windowMs,
                  unsigned long debounceMs);

    void begin() override;
    bool available() override;
    SensorData read() override;
    String getName() const override;

    ActivityMeasurement getLastMeasurement() const;
};
