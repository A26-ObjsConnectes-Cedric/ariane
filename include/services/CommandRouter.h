#pragma once
#include <Arduino.h>
#include "BuzzerService.h"

struct CommandResult
{
    bool success;
    String command;
    String message;
};

class CommandRouter
{
private:
    BuzzerService &buzzerService;
    unsigned long defaultBuzzerDurationMs;
    unsigned long maxBuzzerDurationMs;

public:
    CommandRouter(
        BuzzerService &buzzerService,
        unsigned long defaultBuzzerDurationMs,
        unsigned long maxBuzzerDurationMs);

    CommandResult handle(const String &json);
};
