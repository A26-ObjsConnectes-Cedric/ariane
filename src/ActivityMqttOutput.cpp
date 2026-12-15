#include "../include/outputs/ActivityMqttOutput.h"
#include "../include/services/JsonService.h"

ActivityMqttOutput::ActivityMqttOutput(MqttService &mqttService, const ActivityInput &activityInput, const char *topic)
    : mqttService(mqttService),
      activityInput(activityInput),
      topic(topic)
{
}

void ActivityMqttOutput::begin()
{
}

bool ActivityMqttOutput::send(const SensorData &data)
{
    if (data.getType() != "activity")
    {
        return true; // pas concerné : ce n'est pas un échec
    }

    if (!mqttService.isConnected())
    {
        return false;
    }

    return mqttService.publish(topic, JsonService::toActivityJson(activityInput.getLastMeasurement()));
}

String ActivityMqttOutput::getName() const
{
    return "ActivityMqttOutput";
}
