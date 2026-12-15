#include "../include/services/MessageDisplayService.h"
#include <ArduinoJson.h>

MessageDisplayService::MessageDisplayService(DisplayService &display, size_t maxChars)
    : display(display),
      maxChars(maxChars)
{
}

String MessageDisplayService::toDisplayText(const String &raw)
{
    String out;
    out.reserve(raw.length());

    for (size_t i = 0; i < raw.length(); i++)
    {
        const unsigned char c = static_cast<unsigned char>(raw[i]);

        if (c < 0x20 || c == 0x7F)
        {
            out += ' '; // caractère de contrôle
        }
        else if (c < 0x80)
        {
            out += static_cast<char>(c);
        }
        else if (c == 0xC3 && i + 1 < raw.length())
        {
            // Lettres accentuées latines (UTF-8 sur 2 octets : C3 xx)
            const unsigned char b = static_cast<unsigned char>(raw[++i]);

            if (b >= 0x80 && b <= 0x85) out += 'A';
            else if (b == 0x86) out += "AE";
            else if (b == 0x87) out += 'C';
            else if (b >= 0x88 && b <= 0x8B) out += 'E';
            else if (b >= 0x8C && b <= 0x8F) out += 'I';
            else if (b == 0x91) out += 'N';
            else if (b >= 0x92 && b <= 0x96) out += 'O';
            else if (b >= 0x99 && b <= 0x9C) out += 'U';
            else if (b >= 0xA0 && b <= 0xA5) out += 'a';
            else if (b == 0xA6) out += "ae";
            else if (b == 0xA7) out += 'c';
            else if (b >= 0xA8 && b <= 0xAB) out += 'e';
            else if (b >= 0xAC && b <= 0xAF) out += 'i';
            else if (b == 0xB1) out += 'n';
            else if (b >= 0xB2 && b <= 0xB6) out += 'o';
            else if (b >= 0xB9 && b <= 0xBC) out += 'u';
            else if (b == 0xBF) out += 'y';
            else out += '?';
        }
        else
        {
            // Autre séquence UTF-8 : un seul '?' pour toute la séquence.
            out += '?';
            while (i + 1 < raw.length() && (static_cast<unsigned char>(raw[i + 1]) & 0xC0) == 0x80)
            {
                i++;
            }
        }
    }

    return out;
}

bool MessageDisplayService::handle(const String &json)
{
    JsonDocument doc;
    const DeserializationError error = deserializeJson(doc, json);

    if (error)
    {
        Serial.printf("[Message] Message ignore : JSON invalide (%s)\n", error.c_str());
        return false;
    }

    JsonVariant field = doc["message"];

    if (field.isNull())
    {
        Serial.println("[Message] Message ignore : champ message absent");
        return false;
    }

    if (!field.is<const char *>())
    {
        Serial.println("[Message] Message ignore : message doit etre une chaine de caracteres");
        return false;
    }

    String text = toDisplayText(field.as<String>());
    text.trim();

    if (text.length() == 0)
    {
        Serial.println("[Message] Message ignore : texte vide");
        return false;
    }

    if (text.length() > maxChars)
    {
        text = text.substring(0, maxChars - 3) + "...";
    }

    display.showReceivedMessage(text);
    Serial.printf("[Message] Message recu de Grafana : \"%s\"\n", text.c_str());
    return true;
}
