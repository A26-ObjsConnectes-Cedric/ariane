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