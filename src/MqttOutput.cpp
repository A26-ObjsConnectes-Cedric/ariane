#include "../include/outputs/MqttOutput.h"
#include "../include/services/JsonService.h"

MqttOutput::MqttOutput(MqttService &mqttService, SystemStateService &stateService, const char *topic)
    : mqttService(mqttService),
      stateService(stateService),
      topic(topic)
{
}

void MqttOutput::begin()
{
  
}

bool MqttOutput::send(const SensorData &data)
{
    // Les mesures d'activité sont publiées par ActivityMqttOutput, sur leur
    // propre topic : ce n'est pas une observation du DHT22.
    if (data.getType() == "activity")
    {
        return true;
    }

    if (!mqttService.isConnected())
    {
        return false;
    }

    String payload = JsonService::toJson(data, stateService.getStateName());

    return mqttService.publish(topic, payload);
}

String MqttOutput::getName() const
{
    return "MqttOutput";
}