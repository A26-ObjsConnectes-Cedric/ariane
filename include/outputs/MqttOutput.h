#pragma once

#include "../interfaces/IOutputTarget.h"
#include "../services/MqttService.h"
#include "../services/SystemStateService.h"

class MqttOutput : public IOutputTarget
{
public:
    MqttOutput(MqttService &mqttService, SystemStateService &stateService, const char *topic);

    void begin() override;
    bool send(const SensorData &data) override;
    String getName() const override;

private:
    MqttService &mqttService;
    SystemStateService &stateService;
    const char *topic;
};
