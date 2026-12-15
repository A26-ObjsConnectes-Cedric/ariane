#include "../include/outputs/OledOutput.h"

OledOutput::OledOutput(DisplayService &display)
    : display(display)
{
}

void OledOutput::begin()
{
    display.begin();

    if (!display.isReady())
    {
        return;
    }

    display.showMessage("Ariane", "Systeme actif");
}

bool OledOutput::send(const SensorData &data)
{
    if (!display.isReady())
    {
        return false;
    }

    if (!data.getSource().startsWith("dht22"))
    {
        return true; // donnée qui ne concerne pas l'OLED (ex. bouton) : pas un échec
    }

    display.showObservation(data);

    return true;
}

String OledOutput::getName() const
{
    return "OledOutput";
}
