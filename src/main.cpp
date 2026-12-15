/**
 * @file main.cpp
 * @brief Point d'entrée de l'application Ariane — Itération 11.
 *
 * @details
 * Cette version rend la communication MQTT bidirectionnelle : en plus de
 * publier ses observations, l'ESP32 s'abonne au topic de commandes, reçoit
 * une commande JSON ({"command":"buzzer","duration":1000}), la fait traiter
 * par CommandRouter (qui déclenche BuzzerService sans delay()) puis publie
 * un accusé de réception (ACK) dans le topic des acks.
 *
 *   Observations : ESP32 -> Broker MQTT -> Node-RED
 *   Commande     : Node-RED -> Broker MQTT -> ESP32 -> Buzzer
 *   Confirmation : ESP32 -> Broker MQTT -> Node-RED
 *
 * Dépendance supplémentaire (platformio.ini) : bblanchon/ArduinoJson@^7
 *
 * Rappel de l'itération précédente : publication des observations vers un
 * broker MQTT, au format JSON, enrichies de l'état courant du système.
 *
 * Architecture de cette version :
 *
 *   DhtInput (température) ──┐
 *   DhtInput (humidité) ─────┴──> Application ──> DataValidator
 *                                      │
 *                                      ├──> SystemStateService (état)
 *                                      ├──> SerialOutput
 *                                      ├──> OledOutput ──> DisplayService
 *                                      └──> MqttOutput ──> JsonService (construit le JSON)
 *                                                      └──> MqttService (publie)
 *
 * WifiService et MqttService::update() sont pilotés directement dans
 * loop(), au même titre que StatusLedTask : Application ne les connaît
 * pas, elle ne gère que des IInputSource/IOutputTarget.
 *
 * MqttOutput ne détient qu'une référence vers MqttService et une vers
 * SystemStateService : elle obtient l'état courant (getStateName()),
 * construit le JSON via JsonService (service sans état, méthode statique),
 * puis publie via mqttService.publish(). Elle ne connaît pas WifiService :
 * c'est MqttService qui vérifie lui-même l'état du réseau (WiFi.status())
 * avant de tenter de se connecter au broker.
 *
 * @par Plateforme
 * - Microcontrôleur : ESP32
 * - Capteur          : DHT22
 * - Afficheur        : OLED SSD1306 128x64 (I2C, SDA=21, SCL=22)
 * - Réseau           : WiFi + MQTT (broker défini dans Config.h)
 * - Framework        : Arduino
 * - Environnement    : PlatformIO
 *
 * @par Dépendances (platformio.ini)
 * lib_deps doit inclure : knolleary/PubSubClient, bblanchon/ArduinoJson@^7,
 * tzapu/WiFiManager
 *
 * @version 0.7.0
 */

#include <Arduino.h>
#include <ArduinoJson.h>

#include "../include/config/Config.h"
#include "../include/core/Application.h"
#include "../include/inputs/DhtInput.h"
#include "../include/inputs/ActivityInput.h"
#include "../include/outputs/SerialOutput.h"
#include "../include/outputs/OledOutput.h"
#include "../include/outputs/MqttOutput.h"
#include "../include/outputs/ActivityMqttOutput.h"
#include "../include/services/DisplayService.h"
#include "../include/services/MessageDisplayService.h"
#include "../include/tasks/StatusLedTask.h"
#include "../include/services/SystemStateService.h"
#include "../include/services/WifiService.h"
#include "../include/services/MqttService.h"
#include "../include/services/JsonService.h"
#include "../include/services/BuzzerService.h"
#include "../include/services/CommandRouter.h"

SystemStateService systemStateService(
    ALERT_HUMIDITY_THRESHOLD,
    CRITICAL_HUMIDITY_THRESHOLD);

Application app(systemStateService);

DhtInput dhtTemperatureInput(
    "dht22",
    DhtMeasurement::Temperature,
    DHT_INTERVAL_MS);

DhtInput dhtHumidityInput(
    "dht22",
    DhtMeasurement::Humidity,
    DHT_INTERVAL_MS);

// Bouton d'activité (GPIO 35) : compte les appuis sur périodes de 5 s.
ActivityInput activityInput(
    "button",
    BUTTON_PIN,
    BUTTON_PRESSED_LEVEL,
    ACTIVITY_WINDOW_MS,
    BUTTON_DEBOUNCE_MS);

StatusLedTask statusLed(STATUS_LED_PIN, 500);

WifiService wifiService(WIFI_AP_NAME, WIFI_AP_PASSWORD);
MqttService mqttService(
    MQTT_HOST,
    MQTT_PORT,
    MQTT_CLIENT_ID,
    MQTT_TOPIC_COMMANDS,
    MQTT_RETRY_INTERVAL_MS);

BuzzerService buzzerService(
    BUZZER_PIN,
    BUZZER_FREQUENCY_HZ);

CommandRouter commandRouter(
    buzzerService,
    BUZZER_DEFAULT_DURATION_MS,
    BUZZER_MAX_DURATION_MS);

SerialOutput serialOutput;

DisplayService displayService;
OledOutput oledOutput(displayService);

MqttOutput mqttOutput(mqttService, systemStateService, MQTT_TOPIC_OBSERVATIONS);
ActivityMqttOutput activityMqttOutput(mqttService, activityInput, MQTT_TOPIC_ACTIVITY);

MessageDisplayService messageDisplayService(
    displayService,
    DISPLAY_MESSAGE_MAX_CHARS);

void mqttCallback(char *topic, byte *payload, unsigned int length)
{
    const bool isCommandTopic = strcmp(topic, MQTT_TOPIC_COMMANDS) == 0;
    const bool isObservationAck =
        OBSERVATION_ACK_BEEP_ENABLED && strcmp(topic, MQTT_TOPIC_OBSERVATION_ACKS) == 0;

    const bool isMessageTopic = strcmp(topic, MQTT_TOPIC_MESSAGE) == 0;

    if (!isCommandTopic && !isObservationAck && !isMessageTopic)
    {
        Serial.printf("[MQTT] Message ignore : topic inattendu \"%s\"\n", topic);
        return;
    }

    if (length == 0)
    {
        Serial.printf("[MQTT] Message vide ignore (topic %s)\n", topic);
        return;
    }

    if (length > MQTT_MAX_COMMAND_BYTES)
    {
        Serial.printf("[MQTT] Message refuse : %u octets (maximum %d)\n",
                      length, MQTT_MAX_COMMAND_BYTES);
        return;
    }

    String message;
    message.reserve(length);

    for (unsigned int i = 0; i < length; i++)
    {
        message += static_cast<char>(payload[i]);
    }

    // Message texte envoyé par Grafana : validé puis affiché sur l'OLED.
    if (isMessageTopic)
    {
        messageDisplayService.handle(message);
        return;
    }

    String commandJson = message;

    if (isObservationAck)
    {
        Serial.printf("[ACK observation] %s\n", message.c_str());

        JsonDocument ackDoc;
        const bool ackOk = !deserializeJson(ackDoc, message) && (ackDoc["ok"] | false);

        if (!ackOk || buzzerService.isActive())
        {
            return;
        }

        commandJson = String("{\"command\":\"buzzer\",\"duration\":") +
                      String(BUZZER_ACK_DURATION_MS) + "}";
    }

    const CommandResult result = commandRouter.handle(commandJson);

    const String ack = JsonService::toAckJson(
        result.command,
        result.success,
        result.message);

    Serial.println(ack);
    mqttService.publish(MQTT_TOPIC_ACKS, ack);
}

void setup()
{
    Serial.begin(SERIAL_BAUD_RATE);

    delay(1000);

    buzzerService.begin();
    wifiService.begin();
#if OBSERVATION_ACK_BEEP_ENABLED
    mqttService.addSubscription(MQTT_TOPIC_OBSERVATION_ACKS);
#endif
    mqttService.addSubscription(MQTT_TOPIC_MESSAGE);
    mqttService.begin(mqttCallback);

    app.addInput(&dhtTemperatureInput);
    app.addInput(&activityInput);

    app.addOutput(&serialOutput);
    app.addOutput(&oledOutput);
    app.addOutput(&mqttOutput);
    app.addOutput(&activityMqttOutput);

    app.begin();
    statusLed.begin();

    delay(DHT_INTERVAL_MS / 2);
    dhtHumidityInput.begin();
    app.addInput(&dhtHumidityInput);

    Serial.println("Ariane V13 - Activite (bouton) et message Grafana demarre.");
}

void loop()
{
    wifiService.update();
    mqttService.update();

    app.update();
    statusLed.update();
    buzzerService.update();

    static unsigned long lastNetLogMs = 0;
    if (millis() - lastNetLogMs >= 5000)
    {
        lastNetLogMs = millis();
        Serial.printf("[Reseau] WiFi: %s (%s) | MQTT: %s\n",
                      WiFi.status() == WL_CONNECTED ? "OK" : "NON",
                      WiFi.localIP().toString().c_str(),
                      mqttService.isConnected() ? "OK" : "NON");
    }
}
