#include "../include/inputs/DhtInput.h"
#include "../include/config/Config.h"

DHT DhtInput::dht(DHT_PIN, DHT_TYPE);
bool DhtInput::initialized = false;

DhtInput::DhtInput(String name, DhtMeasurement measurement,
                   unsigned long intervalMs)
    : name(name), measurement(measurement),
      intervalMs(intervalMs), lastRead(0)
{
}

void DhtInput::begin()
{
    if (!initialized)
    {
        dht.begin();
        initialized = true;
    }
    lastRead = millis();
}

bool DhtInput::available()
{
    return millis() - lastRead >= intervalMs;
}

SensorData DhtInput::read()
{
    lastRead = millis();

    if (measurement == DhtMeasurement::Temperature)
    {
        return SensorData(name, "temperature", dht.readTemperature(),
                          "C", lastRead);
    }

    return SensorData(name, "humidity", dht.readHumidity(), "%", lastRead);
}

String DhtInput::getName() const
{
    return name;
}
