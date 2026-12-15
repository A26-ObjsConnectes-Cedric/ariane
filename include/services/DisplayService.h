#pragma once

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "../config/Config.h"
#include "../models/SensorData.h"

class DisplayService
{
public:
    DisplayService();

    void begin();

    bool isReady() const;

    void showMessage(const String &line1, const String &line2);

    void showObservation(const SensorData &data);

    // Mémorise le dernier message valide reçu de Grafana (texte déjà
    // nettoyé) et redessine l'écran.
    void showReceivedMessage(const String &text);

private:
    Adafruit_SSD1306 display;
    bool ready;

    bool hasObservation;
    String observationType;
    float observationValue;
    String observationUnit;

    bool hasReceivedMessage;
    String receivedMessage;

    // Dessine l'écran complet : mesure du DHT22 en haut, message de
    // Grafana (en attente, ou icône + texte) en bas.
    void render();
};
