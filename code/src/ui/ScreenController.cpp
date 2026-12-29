#include "ScreenController.h"

ScreenController::ScreenController()
    : IController(), display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET, 100000UL, 100000UL), RefreshAlarm(100)
{
    ;
}

void ScreenController::setup()
{
    Serial.println("[OLED] Inicjalizacja ekranu");
    Serial.flush();

    ScreenContentService = DeviceController::getInstance().getServiceOrCreate<std::array<String, 8>>("ScreenContent");
    LogBuffer = DeviceController::getInstance().getBufferOrCreate<String>("Log");

    lastContent = {"", "", "", "", "", "", "", ""};

    //Wire.setPins(PIN_SDA, PIN_SCL);
    //Wire.begin(PIN_SDA, PIN_SCL);
    //Wire.setClock(400000); // Wymuszenie stabilnego zegara
    //setup wire przeniesiony do systemController !!!!  

    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C, false, false))
    {
        Serial.println("[OLED] Błąd inicjalizacji ekranu!");
        //LogBuffer->push("[OLED] Błąd inicjalizacji ekranu!");
        isInitialized = false;
    }
    else
    {
        display.cp437(true);
        display.clearDisplay();
        display.setTextColor(SSD1306_WHITE);
        display.setTextSize(1);

        display.setCursor(0, 0);
        display.println("System gotowy!");////////////to delete
        display.display();

        isInitialized = true;
    }
}

void ScreenController::update()
{
    
    if(RefreshAlarm.ready())
    {
        if(!isInitialized) return;

        if(lastContent != ScreenContentService->read())
        {
            lastContent = ScreenContentService->read();

            display.clearDisplay();
            display.setCursor(0, 0);

            std::array<String, 8> content = ScreenContentService->read();

            for(auto line : content)
            {
                display.setTextColor(SSD1306_WHITE, SSD1306_BLACK);
                if(line.length() > 0)
                    if(line[0] == '#')
                    {
                        display.setTextColor(SSD1306_BLACK, SSD1306_WHITE);
                        line.remove(0, 1);
                    }

                if(line.length() > 21)
                    line.remove(21, line.length()-21);

                display.println(line);
            }
        
            display.display();
        }
    }

}