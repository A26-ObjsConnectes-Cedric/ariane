#include "../include/services/DisplayValueService.h"
#include <ArduinoJson.h>

DisplayValueService::DisplayValueService(DisplayService &display, int minValue, int maxValue)
    : display(display),
      minValue(minValue),
      maxValue(maxValue)
{
}

bool DisplayValueService::handle(const String &json)
{
    JsonDocument doc;
    const DeserializationError error = deserializeJson(doc, json);

    if (error)
    {
        Serial.printf("[Display] Message ignore : JSON invalide (%s)\n", error.c_str());
        return false;
    }

    JsonVariant field = doc["display_value"];

    if (field.isNull())
    {
        Serial.println("[Display] Message ignore : champ display_value absent");
        return false;
    }

    // is<int>() refuse les chaînes ("42"), les booléens et les décimaux (42.5).
    if (!field.is<int>())
    {
        Serial.println("[Display] Message ignore : display_value doit etre un entier");
        return false;
    }

    const int value = field.as<int>();

    if (value < minValue || value > maxValue)
    {
        Serial.printf("[Display] Message ignore : valeur %d hors de [%d, %d]\n",
                      value, minValue, maxValue);
        return false;
    }

    display.showDisplayValue(value);
    Serial.printf("[Display] Valeur recue de Grafana : %d\n", value);
    return true;
}
