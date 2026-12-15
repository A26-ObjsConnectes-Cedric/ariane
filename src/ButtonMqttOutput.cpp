#include "../include/outputs/ButtonMqttOutput.h"
#include "../include/services/JsonService.h"

ButtonMqttOutput::ButtonMqttOutput(MqttService &mqttService, const char *topic)
    : mqttService(mqttService),
      topic(topic)
{
}

void ButtonMqttOutput::begin()
{
}

bool ButtonMqttOutput::send(const SensorData &data)
{
    if (data.getType() != "button")
    {
        return true; // pas concerné : ce n'est pas un échec
    }

    if (!mqttService.isConnected())
    {
        return false;
    }

    return mqttService.publish(topic, JsonService::toButtonJson(data));
}

String ButtonMqttOutput::getName() const
{
    return "ButtonMqttOutput";
}
