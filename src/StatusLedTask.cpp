#include "../include/tasks/StatusLedTask.h"
#include <Arduino.h>

StatusLedTask::StatusLedTask(int pin, unsigned long intervalMs)
    : pin(pin), state(false), lastToggleMs(0), intervalMs(intervalMs) {
}

void StatusLedTask::begin() {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
}

void StatusLedTask::update() {
    if (millis() - lastToggleMs >= intervalMs) {
        lastToggleMs = millis();
        state = !state;
        digitalWrite(pin, state ? HIGH : LOW);
    }
}