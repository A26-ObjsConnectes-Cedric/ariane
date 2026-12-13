#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

using MqttCallback = void (*)(char *, byte *, unsigned int);


class MqttService
{
public:
    MqttService(const char *host, uint16_t port, const char *clientId,
                const char *commandTopic, unsigned long retryIntervalMs);

    bool addSubscription(const char *topic);

    void begin(MqttCallback callback);
    void update();
    bool publish(const char *topic, String payload);
    bool isConnected();

private:
    WiFiClient wifiClient;
    PubSubClient client;

    const char *host;
    uint16_t port;
    const char *clientId;
    const char *commandTopic;

    static const int MAX_EXTRA_TOPICS = 3;
    const char *extraTopics[MAX_EXTRA_TOPICS];
    int extraTopicCount;

    unsigned long retryIntervalMs;
    unsigned long lastAttemptMs;

    bool connectAndSubscribe();
};
