#include "../include/services/WifiService.h"
#include "../include/config/Config.h"
#include <WiFi.h>

WifiService::WifiService(const char *apName, const char *apPassword)
    : apName(apName), apPassword(apPassword)
{
}

void WifiService::begin()
{
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);

    manager.setConfigPortalBlocking(false);
    manager.setConnectTimeout(WIFI_CONNECT_TIMEOUT_S);
    manager.setConfigPortalTimeout(0); 
    manager.setTitle("Ariane - Configuration WiFi");

    if (manager.autoConnect(apName, apPassword))
    {
        Serial.printf("[WiFi] Connecte a \"%s\" (%s)\n",
                      WiFi.SSID().c_str(), WiFi.localIP().toString().c_str());
        wasConnected = true;
    }
    else
    {
        Serial.printf("[WiFi] Aucun reseau disponible. Portail ouvert : connecte-toi au WiFi \"%s\" puis ouvre http://192.168.4.1\n",
                      apName);
    }

    lastAttemptMs = millis();
    disconnectedSinceMs = millis();
}

void WifiService::startPortal()
{
    Serial.printf("[WiFi] Reseau indisponible depuis %d s - portail de configuration \"%s\" ouvert\n",
                  (int)(WIFI_PORTAL_DELAY_MS / 1000), apName);
    manager.startConfigPortal(apName, apPassword); // non bloquant
}

void WifiService::update()
{
    if (WiFi.status() == WL_CONNECTED)
    {
        if (!wasConnected)
        {
            Serial.printf("[WiFi] Connecte a \"%s\" (%s)\n",
                          WiFi.SSID().c_str(), WiFi.localIP().toString().c_str());
            wasConnected = true;
        }

        if (manager.getConfigPortalActive())
        {
            manager.stopConfigPortal();
            Serial.println("[WiFi] Portail de configuration ferme");
        }

        disconnectedSinceMs = millis();
        return;
    }

    if (wasConnected)
    {
        Serial.println("[WiFi] Connexion perdue");
        wasConnected = false;
        disconnectedSinceMs = millis();
    }

    manager.process();

    if (millis() - lastAttemptMs >= WIFI_RECONNECT_INTERVAL_MS)
    {
        lastAttemptMs = millis();
        Serial.printf("[WiFi] Non connecte (statut %d) - nouvelle tentative\n",
                      (int)WiFi.status());
        WiFi.reconnect();
    }

    if (!manager.getConfigPortalActive() &&
        millis() - disconnectedSinceMs >= WIFI_PORTAL_DELAY_MS)
    {
        startPortal();
    }
}
