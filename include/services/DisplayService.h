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

    // Mémorise la dernière observation du DHT22 et redessine l'écran.
    void showObservation(const SensorData &data);

    // Mémorise la dernière valeur reçue de Grafana et redessine l'écran.
    void showDisplayValue(int value);

private:
    Adafruit_SSD1306 display;
    bool ready;

    bool hasObservation;
    String observationType;
    float observationValue;
    String observationUnit;

    bool hasDisplayValue;
    int displayValue;

    // Dessine l'écran complet : mesure du DHT22 en haut, valeur de Grafana
    // avec son icône en bas.
    void render();
};
