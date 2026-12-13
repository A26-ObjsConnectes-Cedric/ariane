#include "../include/services/MqttService.h"
#include "../include/config/Config.h"

MqttService::MqttService(const char *host, uint16_t port, const char *clientId,
                         const char *commandTopic, unsigned long retryIntervalMs)
    : client(wifiClient),
      host(host),
      port(port),
      clientId(clientId),
      commandTopic(commandTopic),
      extraTopicCount(0),
      retryIntervalMs(retryIntervalMs),
      lastAttemptMs(0)
{
}

bool MqttService::addSubscription(const char *topic)
{
    if (extraTopicCount >= MAX_EXTRA_TOPICS)
    {
        return false;
    }

    extraTopics[extraTopicCount] = topic;
    extraTopicCount++;
    return true;
}

void MqttService::begin(MqttCallback callback)
{
    client.setServer(host, port);
    client.setCallback(callback);

    client.setBufferSize(512);

    lastAttemptMs = millis() - retryIntervalMs;
}

void MqttService::update()
{
    if (WiFi.status() != WL_CONNECTED)
    {
        return;
    }

    if (!client.connected())
    {
        if (millis() - lastAttemptMs < retryIntervalMs)
        {
            return;
        }

        lastAttemptMs = millis();

        if (connectAndSubscribe())
        {
            Serial.printf("[MQTT] Connecte a %s:%d, abonne a %s\n",
                          host, port, commandTopic);
        }
        else
        {
            Serial.printf("[MQTT] Connexion non etablie, nouvelle tentative dans %lu ms\n",
                          retryIntervalMs);
        }

        return;
    }

    client.loop();
}

bool MqttService::connectAndSubscribe()
{
    if (!client.connect(clientId, MQTT_USER, MQTT_PASSWORD))
    {
        Serial.printf("[MQTT] Echec connexion a %s:%d (code %d)\n",
                      host, port, client.state());
        return false;
    }


    if (!client.subscribe(commandTopic))
    {
        Serial.printf("[MQTT] Connecte mais abonnement refuse : %s\n", commandTopic);
        client.disconnect();
        return false;
    }

    for (int i = 0; i < extraTopicCount; i++)
    {
        if (!client.subscribe(extraTopics[i]))
        {
            Serial.printf("[MQTT] Connecte mais abonnement refuse : %s\n", extraTopics[i]);
            client.disconnect();
            return false;
        }
    }

    return true;
}

bool MqttService::publish(const char *topic, String payload)
{
    if (!client.connected())
    {
        return false;
    }

    return client.publish(topic, payload.c_str());
}

bool MqttService::isConnected()
{
    return client.connected();
}
