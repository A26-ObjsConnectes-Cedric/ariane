#pragma once

#include <Arduino.h>

#include "../models/SensorData.h"
#include "../models/SystemState.h"


class SystemStateService
{
public:
    SystemStateService(float alertHumidityThreshold, float criticalHumidityThreshold);


    void updateFromData(const SensorData &data);

    void setError();

    SystemState getState() const;
    String getStateName() const;

private:
    SystemState currentState;
    float alertHumidityThreshold;
    float criticalHumidityThreshold;
};
