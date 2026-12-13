#pragma once

#include <Arduino.h>
#include <DHT.h>
#include "../interfaces/IInputSource.h"

enum class DhtMeasurement
{
    Temperature,
    Humidity
};

class DhtInput : public IInputSource
{
private:
    String name;
    static DHT dht;
    static bool initialized;
    DhtMeasurement measurement;
    unsigned long intervalMs;
    unsigned long lastRead;

public:
    DhtInput(String name, DhtMeasurement measurement,
             unsigned long intervalMs);

    void begin() override;
    bool available() override;
    SensorData read() override;
    String getName() const override;
};
