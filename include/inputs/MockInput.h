#pragma once
#include "../interfaces/IInputSource.h"

class MockInput : public IInputSource
{
private:
    String name;
    String type;
    String unit;

    float currentValue;
    float step;

    unsigned long intervalMs;
    unsigned long lastRead;

public:
    MockInput(
        String name,
        String type,
        String unit,
        float initialValue,
        float step,
        unsigned long intervalMs
    );

    void begin() override;
    bool available() override;
    SensorData read() override;
    String getName() const override;
};
