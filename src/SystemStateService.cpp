#include "../include/services/SystemStateService.h"

SystemStateService::SystemStateService(float alertHumidityThreshold, float criticalHumidityThreshold)
    : currentState(SystemState::ACTIF),
      alertHumidityThreshold(alertHumidityThreshold),
      criticalHumidityThreshold(criticalHumidityThreshold)
{
}

void SystemStateService::updateFromData(const SensorData &data)
{
    if (data.getType() != "humidity")
    {
        return;
    }

    float humidity = data.getValue();

    if (humidity >= criticalHumidityThreshold)
    {
        currentState = SystemState::CRITIQUE;
    }
    else if (humidity >= alertHumidityThreshold)
    {
        currentState = SystemState::ALERTE;
    }
    else
    {
        currentState = SystemState::ACTIF;
    }
}

void SystemStateService::setError()
{
    currentState = SystemState::ERREUR;
}

SystemState SystemStateService::getState() const
{
    return currentState;
}

String SystemStateService::getStateName() const
{
    switch (currentState)
    {
    case SystemState::ACTIF:
        return "ACTIF";
    case SystemState::ALERTE:
        return "ALERTE";
    case SystemState::CRITIQUE:
        return "CRITIQUE";
    case SystemState::ERREUR:
        return "ERREUR";
    }

    return "INCONNU";
}
