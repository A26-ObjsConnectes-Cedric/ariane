#include "../include/core/Application.h"
#include <Arduino.h>
#include "../include/services/DataValidator.h"

Application::Application(SystemStateService &stateService)
    : inputCount(0),
      outputCount(0),
      lastDiagnosticMs(0),
      diagnosticIntervalMs(5000),
      stateService(stateService)
{
    for (int i = 0; i < MAX_INPUTS; i++)
    {
        inputs[i] = nullptr;
    }

    for (int i = 0; i < MAX_OUTPUTS; i++)
    {
        outputs[i] = nullptr;
    }
}

void Application::addInput(IInputSource *input)
{
    if (inputCount < MAX_INPUTS)
    {
        inputs[inputCount] = input;
        inputCount++;
    }
}

void Application::addOutput(IOutputTarget *output)
{
    if (outputCount < MAX_OUTPUTS)
    {
        outputs[outputCount] = output;
        outputCount++;
    }
}

void Application::begin()
{
    Serial.println("Initialisation des entrées...");

    for (int i = 0; i < inputCount; i++)
    {
        Serial.print("- ");
        Serial.println(inputs[i]->getName());

        inputs[i]->begin();
    }

    Serial.println("Initialisation des sorties...");

    for (int i = 0; i < outputCount; i++)
    {
        Serial.print("- ");
        Serial.println(outputs[i]->getName());

        outputs[i]->begin();
    }

    lastDiagnosticMs = millis();
}

void Application::update()
{
    updateInputs();
    updateDiagnostic();
}

void Application::updateInputs()
{
    for (int i = 0; i < inputCount; i++)
    {
        if (inputs[i]->available())
        {
            SensorData data = inputs[i]->read();
            processData(data);
        }
    }
}

void Application::processData(const SensorData &data)
{
    if (!DataValidator::isValid(data))
    {
        stateService.setError();

        Serial.printf(
            "Donnee invalide rejetee [%s] %s = %.2f %s\n",
            data.getSource().c_str(),
            data.getType().c_str(),
            data.getValue(),
            data.getUnit().c_str());

        return;
    }

    stateService.updateFromData(data);
    sendToOutputs(data);
}

void Application::sendToOutputs(const SensorData &data)
{
    for (int i = 0; i < outputCount; i++)
    {
        if (!outputs[i]->send(data))
        {
            Serial.printf(
                "[Ariane] Echec de la sortie %s (%s = %.2f)\n",
                outputs[i]->getName().c_str(),
                data.getType().c_str(),
                data.getValue());
        }
    }
}

void Application::updateDiagnostic()
{
    if (millis() - lastDiagnosticMs >= diagnosticIntervalMs)
    {
        lastDiagnosticMs = millis();

        Serial.println("[Ariane] Systeme actif");
        Serial.print("[Ariane] Etat: ");
        Serial.println(stateService.getStateName());
        Serial.print("[Ariane] Entrees: ");
        Serial.println(inputCount);
        Serial.print("[Ariane] Sorties: ");
        Serial.println(outputCount);
    }
}