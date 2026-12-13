#pragma once
#include <Arduino.h>
#include <WiFiManager.h>


class WifiService
{
private:
    WiFiManager manager;
    const char *apName;
    const char *apPassword;

    unsigned long lastAttemptMs = 0;
    unsigned long disconnectedSinceMs = 0;
    bool wasConnected = false;

    void startPortal();

public:
    WifiService(const char *apName, const char *apPassword);

    void begin();
    void update();
};
