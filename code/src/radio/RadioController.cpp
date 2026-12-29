#include "RadioController.h"

RadioController::RadioController() : IController(), _TransmitAlarm(20)
{
    ;
}

void RadioController::setup() 
{
    LogBuffer = DeviceController::getInstance().getBufferOrCreate<String>("Log");
    MessageService = DeviceController::getInstance().getServiceOrCreate<Package>("Message");
    Mode = DeviceController::getInstance().getServiceOrCreate<CommunicationMode>("CommunicationMode");
    RadioSettingService = DeviceController::getInstance().getServiceOrCreate<RadioSetting>("RadioSetting");

    Serial.begin(115200);

    SPI.begin(PIN_SCK, PIN_MISO, PIN_MOSI, PIN_CS);
    radio.setRfSwitchPins(PIN_RX_EN, PIN_TX_EN);

    if(Mode->read() == CommunicationMode::Radio)
        isOn = true;
    else isOn = false;

    currentSetting = RadioSettingService->read();

    Serial.printf("[Radio] Start: f=%.2f bw=%.3f sf=%d pwr=%d BUSY=%d\n",
                  currentSetting.Frequency, currentSetting.bw,
                  currentSetting.sf, currentSetting.Power,
                  digitalRead(PIN_BUSY));

    int stan = radio.begin(currentSetting.Frequency, currentSetting.bw, currentSetting.sf, 5, 
        RADIOLIB_SX128X_SYNC_WORD_PRIVATE, currentSetting.Power, 12);

    if(stan == RADIOLIB_ERR_NONE)
    {
        isInitialized = true;
        Serial.println("[Radio] Modul gotowy do pracy.");
        LogBuffer->push(String("[Radio] Modul gotowy do pracy."));
    }
    else
    {
        isInitialized = false;
        Serial.print("[Radio] Blad inicjalizacji! Kod bledu: ");
        Serial.println(stan);
        LogBuffer->push(String("[Radio] Blad inicjalizacji! Kod bladu: " + String(stan)));
        return;
    }

    if(!isOn)
        sleepLoRa();
}

void RadioController::transmit(const Package& package)
{
    int stan = radio.transmit((uint8_t*)&package, sizeof(package));

    if(stan != RADIOLIB_ERR_NONE)
    {
        Serial.print("[Radio] Blad nadawania! Kod: ");
        Serial.println(stan);
        LogBuffer->push("[Radio] Blad nadawania! Kod: " + String(stan));
    }
}

void RadioController::update()
{
    if(!isInitialized)
        return;

    if(currentSetting != RadioSettingService->read())
    {
        if( updateFrequency() &&    updatePower()   &&      updateSF()  &&  updateBW())
            currentSetting = RadioSettingService->read();
    }

    if(isOn)
    {
        if(Mode->read() != CommunicationMode::Radio)
        {
            isOn = false;
            sleepLoRa();
            return;
        }

        if(_TransmitAlarm.ready())
        {
            transmit(MessageService->read());
        }
    }
    else if(Mode->read() == CommunicationMode::Radio)
    {
        isOn = true;
        wakeUpLoRa();
    }
}

void RadioController::sleepLoRa()
{
    radio.standby();
    Serial.println("[Radio] LoRa uspiona.");
    LogBuffer->push("[Radio] LoRa uspiona.");
}

void RadioController::wakeUpLoRa()
{
    int stan = radio.standby();

    if(stan == RADIOLIB_ERR_NONE)
    {
            Serial.println("[Radio] LoRa wybudzona.");
            LogBuffer->push("[Radio] LoRa wybudzona.");

            Serial.println("[Radio] Moduł gotowy do pracy.");
            LogBuffer->push(String("[Radio] Moduł gotowy do pracy."));
    }
    else
    {
        Serial.print("[Radio] Blad inicjalizacji! Kod bledu: ");
        Serial.println(stan);
        LogBuffer->push(String("[Radio] Blad inicjalizacji! Kod bledu: " + String(stan)));

        isOn = false;
        return;
        //while(true);
    }
}

bool RadioController::updateFrequency()
{
    if(currentSetting.Frequency != RadioSettingService->read().Frequency)
    {
        int stan = radio.setFrequency(RadioSettingService->read().Frequency);
        if(stan != RADIOLIB_ERR_NONE)
        {
            Serial.println("[Radio] Blad zmiany czestotliwosci!");
            LogBuffer->push(String("[Radio] Blad zmiany czestotliwosci!"));
            LogBuffer->push(String("Blad Freq: " + String(stan)));
            return false;
        }
    }

    return true;
}

bool RadioController::updatePower()
{
    if(currentSetting.Power != RadioSettingService->read().Power)
    {
        int stan = radio.setOutputPower(RadioSettingService->read().Power);
        if(stan != RADIOLIB_ERR_NONE)
        {
            Serial.println("[Radio] Bla zmiany mocy!");
            LogBuffer->push(String("[Radio] Blad zmiany mocy!"));
            LogBuffer->push(String("Blad Pwr: " + String(stan)));
            return false;
        }
    }

    return true;
}

bool RadioController::updateSF()
{
    if(currentSetting.sf != RadioSettingService->read().sf)
    {
        int stan = radio.setSpreadingFactor(RadioSettingService->read().sf);
        if(stan != RADIOLIB_ERR_NONE)
        {
            Serial.println("[Radio] Blad zmiany SF!");
            LogBuffer->push(String("[Radio] Blad zmiany SF!"));
            LogBuffer->push(String("Blad SF: " + String(stan)));
            return false;
        }
    }

    return true;
}

bool RadioController::updateBW()
{
    if(currentSetting.bw != RadioSettingService->read().bw)
    {
        int stan = radio.setBandwidth(RadioSettingService->read().bw);
        if(stan != RADIOLIB_ERR_NONE)
        {
            Serial.println("[Radio] Blad zmiany BW!");
            LogBuffer->push(String("[Radio] Blad zmiany BW!"));
            LogBuffer->push(String("Blad BW: " + String(stan)));
            return false;
        }
    }
    return true;
}
