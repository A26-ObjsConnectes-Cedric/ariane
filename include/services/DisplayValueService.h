#pragma once

#include <Arduino.h>
#include "DisplayService.h"

// Valide un message MQTT {"display_value": N} venant de Grafana (via
// Node-RED) et, s'il est valide, demande à DisplayService de l'afficher.
//
// Un message invalide est ignoré : la dernière valeur valide reste affichée.
class DisplayValueService
{
private:
    DisplayService &display;
    int minValue;
    int maxValue;

public:
    DisplayValueService(DisplayService &display, int minValue, int maxValue);

    // Retourne true si la valeur a été acceptée et affichée.
    bool handle(const String &json);
};
