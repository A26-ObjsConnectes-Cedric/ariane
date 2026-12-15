#pragma once

#include <Arduino.h>
#include "../models/SensorData.h"
#include "../models/ActivityMeasurement.h"


class JsonService
{
public:
    static String toJson(const SensorData &data, String stateName);

    // Mesure d'activité : {"count":12,"window_ms":5000,"rate_per_sec":2.4,"uptime_ms":185320}
    static String toActivityJson(const ActivityMeasurement &measurement);

    static String toAckJson(
        const String &command,
        bool success,
        const String &message);
};