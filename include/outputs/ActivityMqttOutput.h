#pragma once

#include "../interfaces/IOutputTarget.h"
#include "../inputs/ActivityInput.h"
#include "../services/MqttService.h"

// Publie sur MQTT la mesure d'activité complète (count, window_ms,
// rate_per_sec, uptime_ms). Les autres types de données ne la concernent
// pas : elle les ignore sans signaler d'échec.
class ActivityMqttOutput : public IOutputTarget
{
public:
    ActivityMqttOutput(MqttService &mqttService, const ActivityInput &activityInput, const char *topic);

    void begin() override;
    bool send(const SensorData &data) override;
    String getName() const override;

private:
    MqttService &mqttService;
    const ActivityInput &activityInput;
    const char *topic;
};
