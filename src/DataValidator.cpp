#include "../include/config/Config.h"
#include "../include/services/DataValidator.h"
#include <Arduino.h>
#include <math.h>

bool DataValidator::isValid(const SensorData &data)
{
    if (data.getType() == "temperature")
    {
        return isTemperatureValid(data.getValue());
    }

    if (data.getType() == "humidity")
    {
        return isHumidityValid(data.getValue());
    }

    if (data.getType() == "button")
    {
        return isButtonValid(data.getValue());
    }

    return false;
}

bool DataValidator::isTemperatureValid(float value)
{
    if (isnan(value))
    {
        return false;
    }

    return value >= TEMPS_MIN && value <= TEMPS_MAX;
}

bool DataValidator::isHumidityValid(float value)
{
    if (isnan(value))
    {
        return false;
    }

    return value >= HUMIDITY_MIN && value <= HUMIDITY_MAX;
}

bool DataValidator::isButtonValid(float value)
{
    // Seuls les boutons 1 et 2 existent.
    return value == BUTTON_1_ID || value == BUTTON_2_ID;
}
