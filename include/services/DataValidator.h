#pragma once

#include "../models/SensorData.h"

class DataValidator
{
public:
    static bool isValid(const SensorData &data);

private:
    static bool isTemperatureValid(float value);
    static bool isHumidityValid(float value);
    static bool isActivityRateValid(float value);
};