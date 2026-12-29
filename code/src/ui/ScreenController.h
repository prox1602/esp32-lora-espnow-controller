#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "RobotManagementSystem.h"
#include <array>

class ScreenController : public IController
{
    const int SCREEN_WIDTH = 128;
    const int SCREEN_HEIGHT = 64;
    const int OLED_RESET = -1;

    const int PIN_SDA = 8;
    const int PIN_SCL = 9;
    
    Adafruit_SSD1306 display;
    Alarm RefreshAlarm;

    Service<std::array<String, 8>>* ScreenContentService;
    Buffer<String>* LogBuffer;

    std::array<String, 8> lastContent;

    bool isInitialized = false;
public:
    ScreenController();

    void setup() override;

    void update() override;
};