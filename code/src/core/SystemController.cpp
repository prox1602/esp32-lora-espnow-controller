#include "SystemController.h"

SystemController::SystemController() : IController(), RefreshAlarm(100)
{
    ;
}

void SystemController::pushToLog(String message)
{
    for(int i = 7; i >0; i--)
    {
        LogArray[i] = LogArray[i-1];
    }
    LogArray[0] = message;
}

void SystemController::setup()
{
    Serial.begin(115200);
    Mode = DeviceController::getInstance().getServiceOrCreate<CommunicationMode>("CommunicationMode");
    //Mode->publish(CommunicationMode::EspNow);
    RadioSettingService = DeviceController::getInstance().getServiceOrCreate<RadioSetting>("RadioSetting");
    MixerSettingService = DeviceController::getInstance().getServiceOrCreate<MixerSetting>("MixerSetting");
    ScreenContentService = DeviceController::getInstance().getServiceOrCreate<std::array<String, 8>>("ScreenContent");

    EncoderButtonStateBuffer = DeviceController::getInstance().getBufferOrCreate<ButtonState>("EncoderButtonState");
    EncoderImpulsesService = DeviceController::getInstance().getServiceOrCreate<int>("EncoderImpulses");

    LogBuffer = DeviceController::getInstance().getBufferOrCreate<String>("Log");
}

void SystemController::update()
{
    if(currentRadioSetting != RadioSettingService->read())
        currentRadioSetting = RadioSettingService->read();
    if(currentMixerSetting != MixerSettingService->read())
        currentMixerSetting = MixerSettingService->read();

    if(!LogBuffer->empty())
    {
        pushToLog(LogBuffer->read());
        LogBuffer->pop();
    }

    if(RefreshAlarm.ready())
    {
        std::array<String, 8> content = {"", "", "", "", "", "", "", ""};
        if(systemMode == SystemMode::MainPage)
        {

            if(!EncoderButtonStateBuffer->empty())
            {
                if(EncoderButtonStateBuffer->read() == ButtonState::Clicked)
                {
                    systemMode = SystemMode::Menu;
                    EncoderButtonStateBuffer->pop();
                }
            }

            content[0] = "Tryb pracy:  ";

            if(Mode->read() == CommunicationMode::None)
            {
                content[0] += "None";
                content[1] = "";
                content[2] = "";
            }
            else if(Mode->read() == CommunicationMode::EspNow)
            {
                content[0] += "Esp-now";
                content[1] = "";
                content[2] = "";
            }
            else if(Mode->read() == CommunicationMode::Radio)
            {
                content[0] += "Radio";
                content[1] = "Czestotliwosc:  ";
                content[1] += String(currentRadioSetting.Frequency);
                content[2] = "Moc:  ";
                content[2] = String(currentRadioSetting.Power);
            }

            content[3] = "--Log";
            for(int i = 0; i < 16; i++)
                content[3] += "-";


            content[4] += LogArray[2];
            content[5] = LogArray[1];
            content[6] = LogArray[0];
            content[7] = "  Menu ";
            content[7] += (char)16;
            content[7] += (char)9;
            content[7] += "  Log ";
            content[7] += (char)16;
            content[7] += (char)16;
            content[7] += (char)9;
        }
        else if(systemMode == SystemMode::Log)
        {
            for(int i = 7; i >= 0; i--)
                content[7-i] += LogArray[i];
        }
        else if(systemMode == SystemMode::Menu)
        {
            if(!EncoderButtonStateBuffer->empty())
            {
                if(EncoderButtonStateBuffer->read() == ButtonState::Clicked)
                {
                    systemMode = SystemMode::MainPage;
                    EncoderButtonStateBuffer->pop();
                }
            }

            if(currentChoosenPosition + EncoderImpulsesService->read() >= 0 &&
                currentChoosenPosition + EncoderImpulsesService->read() < 8)
                currentChoosenPosition += EncoderImpulsesService->read();

            content[currentChoosenPosition] = "#";

            content[0] += "Tryb pracy: ";

            if(Mode->read() == CommunicationMode::None)
                content[0] += "None";
            else if(Mode->read() == CommunicationMode::EspNow)
                content[0] += "Esp-now";
            else if(Mode->read() == CommunicationMode::Radio)
                content[0] += "Radio";

            content[1] += "Czestotliwosc:  " + String(currentRadioSetting.Frequency);
            content[2] += "Moc:  " + String(currentRadioSetting.Power);
            content[3] += "Spreading Factor:  " + String(currentRadioSetting.sf);
            content[4] += "Bandwidth:  " + String(currentRadioSetting.bw);
        }

        ScreenContentService->publish(content);
    }
}