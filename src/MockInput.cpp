#include "../include/inputs/MockInput.h"
#include <Arduino.h>

MockInput::MockInput(
    String name,
    String type,
    String unit,
    float initialValue,
    float step,
    unsigned long intervalMs
)
    :
    name(name),
    type(type),
    unit(unit),
    currentValue(initialValue),
    step(step),
    intervalMs(intervalMs),
    lastRead(0)
{
}

void MockInput::begin()
{
}

bool MockInput::available()
{
    return millis() - lastRead >= intervalMs;
}

SensorData MockInput::read()
{
    lastRead = millis();

    currentValue += step;

    return SensorData(
        name,
        type,
        currentValue,
        unit,
        millis()
    );
}

String MockInput::getName() const
{
    return name;
}