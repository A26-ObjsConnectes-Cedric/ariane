#include "../include/services/DisplayService.h"

DisplayService::DisplayService()
    : display(OLED_WIDTH, OLED_HEIGHT, &Wire, OLED_RESET_PIN),
      ready(false)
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
    if (!ready)
    {
        return;
    }

    display.clearDisplay();

    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("Ariane");
    display.drawLine(0, 10, OLED_WIDTH, 10, SSD1306_WHITE);

    display.setCursor(0, 20);
    display.println("Source: dht22");

    display.setCursor(0, 32);
    display.print("Type: ");
    display.println(data.getType());

    display.setCursor(0, 44);
    display.print("Valeur: ");
    display.print(data.getValue(), 2);
    display.print(" ");
    display.println(data.getUnit());

    display.display();
}
