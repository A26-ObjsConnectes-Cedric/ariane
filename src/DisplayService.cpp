#include "../include/services/DisplayService.h"
#include "../include/assets/Icons.h"

DisplayService::DisplayService()
    : display(OLED_WIDTH, OLED_HEIGHT, &Wire, OLED_RESET_PIN),
      ready(false),
      hasObservation(false),
      observationValue(0),
      hasReceivedMessage(false)
{
}

void DisplayService::begin()
{
    Wire.begin(OLED_SDA_PIN, OLED_SCL_PIN);

    ready = display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDRESS);

    if (!ready)
    {
        return;
    }

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    showMessage("Ariane", "Demarrage...");
}

bool DisplayService::isReady() const
{
    return ready;
}

void DisplayService::showMessage(const String &line1, const String &line2)
{
    if (!ready)
    {
        return;
    }

    display.clearDisplay();

    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println(line1);
    display.drawLine(0, 10, OLED_WIDTH, 10, SSD1306_WHITE);

    display.setCursor(0, 24);
    display.println(line2);

    display.display();
}

void DisplayService::showObservation(const SensorData &data)
{
    observationType = data.getType();
    observationValue = data.getValue();
    observationUnit = data.getUnit();
    hasObservation = true;

    render();
}

void DisplayService::showReceivedMessage(const String &text)
{
    receivedMessage = text;
    hasReceivedMessage = true;

    render();
}

void DisplayService::render()
{
    if (!ready)
    {
        return;
    }

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);

    // En-tête
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("Ariane");
    display.drawLine(0, 10, OLED_WIDTH, 10, SSD1306_WHITE);

    // Zone haute : dernière mesure du DHT22
    if (hasObservation)
    {
        display.setCursor(0, 14);
        display.println("Source: dht22");

        display.setCursor(0, 24);
        display.print("Type: ");
        display.println(observationType);

        display.setCursor(0, 34);
        display.print("Valeur: ");
        display.print(observationValue, 2);
        display.print(" ");
        display.println(observationUnit);
    }
    else
    {
        display.setCursor(0, 24);
        display.println("Mesure en attente...");
    }

    display.drawLine(0, 45, OLED_WIDTH, 45, SSD1306_WHITE);

    // Zone basse : deux états distincts
    if (!hasReceivedMessage)
    {
        // État "En attente" : aucun message valide reçu, pas d'icône.
        display.setCursor(0, 52);
        display.print("En attente...");
    }
    else
    {
        // État "Message reçu" : icône + texte sur deux lignes au plus.
        display.drawBitmap(0, 47, iconActivity, ICON_ACTIVITY_WIDTH, ICON_ACTIVITY_HEIGHT, SSD1306_WHITE);

        String line1 = receivedMessage;
        String line2 = "";

        if (receivedMessage.length() > DISPLAY_LINE_CHARS)
        {
            // Coupe au dernier espace de la première ligne, sinon à la limite.
            int split = receivedMessage.lastIndexOf(' ', DISPLAY_LINE_CHARS);
            if (split <= 0)
            {
                split = DISPLAY_LINE_CHARS;
            }

            line1 = receivedMessage.substring(0, split);
            line2 = receivedMessage.substring(split);
            line1.trim();
            line2.trim();
        }

        display.setCursor(20, 47);
        display.print(line1);
        display.setCursor(20, 56);
        display.print(line2);
    }

    display.display();
}
