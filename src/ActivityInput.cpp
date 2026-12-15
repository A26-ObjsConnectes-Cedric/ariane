#include "../include/inputs/ActivityInput.h"

ActivityInput::ActivityInput(String name,
                             uint8_t pin,
                             int pressedLevel,
                             unsigned long windowMs,
                             unsigned long debounceMs)
    : name(name),
      pin(pin),
      pressedLevel(pressedLevel),
      windowMs(windowMs),
      debounceMs(debounceMs),
      previouslyPressed(false),
      lastPressMs(0),
      hasPress(false),
      count(0),
      windowStartMs(0),
      measurementReady(false),
      lastMeasurement{0, 0, 0.0, 0}
{
}

void ActivityInput::begin()
{
    pinMode(pin, INPUT);

    // Un bouton déjà enfoncé au démarrage n'est pas compté.
    previouslyPressed = isPressed();

    count = 0;
    windowStartMs = millis();
}

bool ActivityInput::isPressed() const
{
    return digitalRead(pin) == pressedLevel;
}

void ActivityInput::countPress(unsigned long nowMs)
{
    const bool pressed = isPressed();
    const bool newPress = pressed && !previouslyPressed;

    // État mémorisé à chaque passage : un appui maintenu n'est plus un front.
    previouslyPressed = pressed;

    if (!newPress)
    {
        return;
    }

    // Anti-rebond : on ignore un front trop proche du précédent.
    if (hasPress && (nowMs - lastPressMs) < debounceMs)
    {
        return;
    }

    lastPressMs = nowMs;
    hasPress = true;
    count++;
}

void ActivityInput::closeWindowIfElapsed(unsigned long nowMs)
{
    if (nowMs - windowStartMs < windowMs)
    {
        return;
    }

    lastMeasurement.count = count;
    lastMeasurement.windowMs = windowMs;
    lastMeasurement.ratePerSec = static_cast<double>(count) / (static_cast<double>(windowMs) / 1000.0);
    lastMeasurement.uptimeMs = nowMs;
    measurementReady = true;

    // Remise à zéro et nouvelle période. On avance sur un multiple de la
    // période (et non sur nowMs) pour éviter des erreurs ; si loop() a été
    // retardée de plusieurs périodes, les périodes manquées sont sautées.
    count = 0;
    windowStartMs = nowMs - ((nowMs - windowStartMs) % windowMs);
}

bool ActivityInput::available()
{
    if (measurementReady)
    {
        return true;
    }

    const unsigned long nowMs = millis();

    countPress(nowMs);
    closeWindowIfElapsed(nowMs);

    return measurementReady;
}

SensorData ActivityInput::read()
{
    measurementReady = false;

    return SensorData(
        "button",
        "activity",
        static_cast<float>(lastMeasurement.ratePerSec),
        "press/s",
        lastMeasurement.uptimeMs);
}

String ActivityInput::getName() const
{
    return name;
}

ActivityMeasurement ActivityInput::getLastMeasurement() const
{
    return lastMeasurement;
}
