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

private:
    Adafruit_SSD1306 display;
    bool ready;
};
