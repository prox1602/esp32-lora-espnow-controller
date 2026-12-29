#include "MemoryController.h"
#include <functional>

MemoryController::MemoryController() : IController()
{
    ;
}

void MemoryController::setup()
{
    RadioSettingService = DeviceController::getInstance().getServiceOrCreate<RadioSetting>("RadioSetting");
    LogBuffer = DeviceController::getInstance().getBufferOrCreate<String>("Log");
    MixerSettingService = DeviceController::getInstance().getServiceOrCreate<MixerSetting>("MixerSetting");
    Mode = DeviceController::getInstance().getServiceOrCreate<CommunicationMode>("CommunicationMode");

    _SaveModeTrigger = DeviceController::getInstance().getTriggerOrCreate("SaveModeTrigger");
    _SaveRadioSettingsTrigger = DeviceController::getInstance().getTriggerOrCreate("SaveRadioSettingsTrigger");
    _SaveMixerSettingsTrigger = DeviceController::getInstance().getTriggerOrCreate("SaveMixerSettingsTrigger"); 

    _SaveModeTrigger->addCallback([this](){
        this->saveModeSetting();
    });

    _SaveRadioSettingsTrigger->addCallback([this](){
        this->saveRadioSetting();
    });

    _SaveMixerSettingsTrigger->addCallback([this](){
        this->saveOutputSetting();
    });

    DeviceController::getInstance().getTriggerOrCreate("saveRadioSetting")->addCallback([this]()
    {
        this->saveRadioSetting();
    });

    DeviceController::getInstance().getTriggerOrCreate("saveOutputSetting")->addCallback([this]()
    {
        this->saveOutputSetting();
    });

    DeviceController::getInstance().getTriggerOrCreate("saveModeSetting")->addCallback([this]()
    {
        this->saveModeSetting();
    });

    Memory.begin("config", false);

    loadModeSetting();
    loadRadioSetting();
    loadOutputSetting();
}

void MemoryController::update()
{
    ;
}

void MemoryController::saveRadioSetting()
{
    RadioSetting savingSetting = RadioSettingService->read();
    size_t savedBytes = Memory.putBytes("current_setting", &savingSetting, sizeof(RadioSetting));

    if(savedBytes == sizeof(RadioSetting))
    {
        Serial.println("Zapisano ustawienia do pamięci Flash!");
    }
    else
    {
        Serial.println("Błąd: Nie udało się zapisać danych.");
    }
}

void MemoryController::loadRadioSetting()
{
    size_t size = Memory.getBytesLength("current_setting");
    
    RadioSetting loadedSetting;

    if(size == sizeof(RadioSetting))
    {

        Memory.getBytes("current_setting", &loadedSetting, sizeof(RadioSetting));
        Serial.println("Wczytano ustawienia z pamięci Flash.");
        LogBuffer->push("Wczytano ustawienia z pamięci Flash.");

        RadioSettingService->publish(loadedSetting);
    }
    else
    {
        loadedSetting.Frequency = 2400.0;
        loadedSetting.Power = 10;
        loadedSetting.sf = 7;
        loadedSetting.bw = 812.5;

        
        RadioSettingService->publish(loadedSetting);
        this->saveRadioSetting();
    }
}

void MemoryController::saveOutputSetting()
{
    MixerSetting savingSetting = MixerSettingService->read();
    size_t savedBytes = Memory.putBytes("output_setting", &savingSetting, sizeof(MixerSetting));

    if(savedBytes == sizeof(MixerSetting))
    {
        Serial.println("Zapisano ustawienia do pamięci Flash!");
    }
    else
    {
        Serial.println("Błąd: Nie udało się zapisać danych.");
    }
}

void MemoryController::loadOutputSetting()
{
    size_t size = Memory.getBytesLength("output_setting");
    
    MixerSetting loadedSetting;

    if(size == sizeof(MixerSetting))
    {

        Memory.getBytes("output_setting", &loadedSetting, sizeof(MixerSetting));
        Serial.println("Wczytano ustawienia z pamięci Flash.");
        LogBuffer->push("Wczytano ustawienia z pamięci Flash.");

        MixerSettingService->publish(loadedSetting);
    }
    else
    {
        for(int i = 0; i < 16; i++)
        {
            loadedSetting.channelMap[i] = InputSource::NONE;
        }

        
        MixerSettingService->publish(loadedSetting);
        this->saveOutputSetting();
    }
}

void MemoryController::saveModeSetting()
{
    CommunicationMode savingSetting = Mode->read();
    size_t savedBytes = Memory.putBytes("mode", &savingSetting, sizeof(CommunicationMode));

    if(savedBytes == sizeof(CommunicationMode))
    {
        //Serial.println("Zapisano ustawienia do pamięci Flash!");
    }
    else
    {
        Serial.println("Błąd: Nie udało się zapisać danych.");
    }
}

void MemoryController::loadModeSetting()
{
    size_t size = Memory.getBytesLength("mode");
    
    CommunicationMode loadedSetting;

    if(size == sizeof(CommunicationMode))
    {

        Memory.getBytes("mode", &loadedSetting, sizeof(CommunicationMode));
        //Serial.println("Wczytano ustawienia z pamięci Flash.");
        //LogBuffer->push("Wczytano ustawienia z pamięci Flash.");

        Mode->publish(loadedSetting);
    }
    else
    {
        for(int i = 0; i < 16; i++)
        {
            loadedSetting = CommunicationMode::EspNow;
        }

        
        Mode->publish(loadedSetting);
        this->saveModeSetting();
    }
}