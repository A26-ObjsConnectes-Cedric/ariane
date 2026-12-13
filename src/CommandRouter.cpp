#include "../include/services/CommandRouter.h"
#include <ArduinoJson.h>

CommandRouter::CommandRouter(
    BuzzerService &buzzerService,
    unsigned long defaultBuzzerDurationMs,
    unsigned long maxBuzzerDurationMs)
    : buzzerService(buzzerService),
      defaultBuzzerDurationMs(defaultBuzzerDurationMs),
      maxBuzzerDurationMs(maxBuzzerDurationMs)
{
}

CommandResult CommandRouter::handle(const String &json)
{
    JsonDocument doc;
    const DeserializationError error = deserializeJson(doc, json);

    if (error)
    {
        return {false, "", "JSON invalide"};
    }

    const char *commandValue = doc["command"] | "";
    const String command = commandValue;

    if (command.length() == 0)
    {
        return {false, "", "Champ command manquant"};
    }

    if (command == "buzzer")
    {
        unsigned long durationMs = defaultBuzzerDurationMs;

        if (!doc["duration"].isNull())
        {
            if (!doc["duration"].is<unsigned long>())
            {
                return {false, command, "Le champ duration doit etre un entier positif"};
            }

            durationMs = doc["duration"].as<unsigned long>();
        }

        if (durationMs == 0 || durationMs > maxBuzzerDurationMs)
        {
            return {false, command, "Duree du buzzer hors limites"};
        }

        if (!buzzerService.start(durationMs))
        {
            return {false, command, "Impossible de demarrer le buzzer"};
        }

        return {true, command, "Alerte sonore declenchee"};
    }

    return {false, command, "Commande inconnue"};
}