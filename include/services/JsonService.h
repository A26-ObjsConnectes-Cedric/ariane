#pragma once

#include <Arduino.h>
#include "../models/SensorData.h"


class JsonService
{
public:
    static String toJson(const SensorData &data, String stateName);

    static String toAckJson(
        const String &command,
        bool success,
        const String &message);
};