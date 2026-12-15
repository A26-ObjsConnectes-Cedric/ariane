#pragma once

#include <Arduino.h>
#include "../models/SensorData.h"


class JsonService
{
public:
    static String toJson(const SensorData &data, String stateName);

    // Événement de bouton : {"button":2,"event":"pressed","uptime_ms":185320}
    static String toButtonJson(const SensorData &data);

    static String toAckJson(
        const String &command,
        bool success,
        const String &message);
};