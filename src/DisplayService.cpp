#include "../include/services/DisplayService.h"
#include "../include/assets/Icons.h"

DisplayService::DisplayService()
    : display(OLED_WIDTH, OLED_HEIGHT, &Wire, OLED_RESET_PIN),
      ready(false),
      hasObservation(false),
      observationValue(0),
      hasDisplayValue(false),
      displayValue(0)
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

void DisplayService::showDisplayValue(int value)
{
    displayValue = value;
    hasDisplayValue = true;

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
        display.println("En attente...");
    }

    // Zone basse : valeur reçue de Grafana + icône
    display.drawLine(0, 45, OLED_WIDTH, 45, SSD1306_WHITE);

    display.drawBitmap(0, 47, iconButton, ICON_BUTTON_WIDTH, ICON_BUTTON_HEIGHT, SSD1306_WHITE);

    display.setTextSize(2);
    display.setCursor(22, 47);
    if (hasDisplayValue)
    {
        display.print(displayValue);
    }
    else
    {
        display.print("--");
    }

    display.setTextSize(1);
    display.setCursor(70, 47);
    display.print("Valeur");
    display.setCursor(70, 56);
    display.print("Grafana");

    display.display();
}
