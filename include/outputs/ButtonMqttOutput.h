#pragma once

#include "../interfaces/IOutputTarget.h"
#include "../services/MqttService.h"

// Publie les événements de boutons sur le topic MQTT dédié. Les autres
// types de données ne la concernent pas (elle les ignore sans erreur).
class ButtonMqttOutput : public IOutputTarget
{
public:
    ButtonMqttOutput(MqttService &mqttService, const char *topic);

    void begin() override;
    bool send(const SensorData &data) override;
    String getName() const override;

private:
    MqttService &mqttService;
    const char *topic;
};
