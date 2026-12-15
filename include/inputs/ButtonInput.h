#pragma once

#include <Arduino.h>
#include "../interfaces/IInputSource.h"

// Lit les deux boutons physiques de la carte et produit un événement par
// appui valide.
//
// - Un événement est créé sur le FRONT d'appui (bouton relâché -> appuyé) :
//   un appui maintenu ne génère donc qu'un seul événement.
// - Deux événements consécutifs, peu importe le bouton, sont séparés d'au
//   moins minIntervalMs. L'attente se fait avec millis() : aucune pause,
//   le reste de l'application continue de tourner.
// - Le bouton est encodé dans SensorData : source "button", type "button",
//   valeur 1 ou 2, horodatage = millis() au moment de l'appui.
class ButtonInput : public IInputSource
{
private:
    String name;
    uint8_t pins[2];
    int pressedLevel;
    unsigned long minIntervalMs;

    bool previouslyPressed[2];

    unsigned long lastEventMs;
    bool hasSentEvent;

    bool eventPending;
    int pendingButton;
    unsigned long pendingTimestampMs;

    bool isPressed(int index) const;
    bool intervalElapsed(unsigned long nowMs) const;

public:
    ButtonInput(String name,
                uint8_t button1Pin,
                uint8_t button2Pin,
                int pressedLevel,
                unsigned long minIntervalMs);

    void begin() override;
    bool available() override;
    SensorData read() override;
    String getName() const override;
};
