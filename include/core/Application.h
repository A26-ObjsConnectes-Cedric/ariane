#pragma once
#include "../interfaces/IInputSource.h"
#include "../interfaces/IOutputTarget.h"
#include "../services/SystemStateService.h"

const int MAX_INPUTS = 10;
const int MAX_OUTPUTS = 10;

class Application
{
private:
    IInputSource* inputs[MAX_INPUTS];
    IOutputTarget* outputs[MAX_OUTPUTS];

    int inputCount;
    int outputCount;

    unsigned long lastDiagnosticMs;
    unsigned long diagnosticIntervalMs;

    SystemStateService& stateService;

    void updateInputs();
    void updateDiagnostic();

    void processData(const SensorData &data);

    void sendToOutputs(const SensorData &data);

public:
    explicit Application(SystemStateService& stateService);

    void addInput(IInputSource* input);
    void addOutput(IOutputTarget* output);

    void begin();
    void update();
};