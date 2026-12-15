#pragma once

#include <Arduino.h>
#include "DisplayService.h"

// Valide un message MQTT {"message": "texte"} venant de Grafana (via
// Node-RED) et, s'il est valide, demande à DisplayService de l'afficher.
//
// Un message invalide est ignoré : le dernier message valide reste affiché.
class MessageDisplayService
{
private:
    DisplayService &display;
    size_t maxChars;

    // Remplace les accents et les caractères non affichables (police de
    // base de l'OLED : ASCII seulement).
    static String toDisplayText(const String &raw);

public:
    MessageDisplayService(DisplayService &display, size_t maxChars);

    // Retourne true si le message a été accepté et affiché.
    bool handle(const String &json);
};
