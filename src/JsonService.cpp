#include "../include/services/JsonService.h"
#include <ArduinoJson.h>

String JsonService::toJson(const SensorData &data, String stateName)
{
    String json = "{";

    json += "\"source\":\"" + data.getSource() + "\",";
    json += "\"type\":\"" + data.getType() + "\",";
    json += "\"value\":" + String(data.getValue(), 2) + ",";
    json += "\"unit\":\"" + data.getUnit() + "\",";
    json += "\"timestamp\":" + String(data.getTimestamp()) + ",";
    json += "\"state\":\"" + stateName + "\"";

    json += "}";

    return json;
}

String JsonService::toButtonJson(const SensorData &data)
{
    JsonDocument doc;

    doc["button"] = static_cast<int>(data.getValue());
    doc["event"] = "pressed";
    doc["uptime_ms"] = data.getTimestamp();

    String json;
    serializeJson(doc, json);

    return json;
}

String JsonService::toAckJson(
    const String &command,
    bool success,
    const String &message)
{
    JsonDocument doc;

    doc["type"] = "ack";
    doc["command"] = command;
    doc["ok"] = success;
    doc["message"] = message;
    doc["timestamp"] = millis();

    String json;
    serializeJson(doc, json);

    return json;
}