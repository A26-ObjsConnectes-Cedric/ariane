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

String JsonService::toActivityJson(const ActivityMeasurement &measurement)
{
    JsonDocument doc;

    doc["count"] = measurement.count;
    doc["window_ms"] = measurement.windowMs;
    // Arrondi à 2 décimales : 12 appuis / 5 s -> 2.4
    doc["rate_per_sec"] = round(measurement.ratePerSec * 100.0) / 100.0;
    doc["uptime_ms"] = measurement.uptimeMs;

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