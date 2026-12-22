#include "ESPnowController.h"

ESPnowController::ESPnowController() : IController(), TransmitAlarm(20)
{
    ;
}

void ESPnowController::setup()
{
    LogBuffer = DeviceController::getInstance().getBufferOrCreate<String>("Log");
    MessageService = DeviceController::getInstance().getServiceOrCreate<Package>("Message");
    Mode = DeviceController::getInstance().getServiceOrCreate<CommunicationMode>("CommunicationMode");

    
    memset(&peerInfo, 0, sizeof(peerInfo));
    memcpy(peerInfo.peer_addr, adress, 6);

    peerInfo.channel = 0;
    peerInfo.encrypt = false;



    if(Mode->read() == CommunicationMode::EspNow)
    {
        isOn = true;
        wakeUpEspNow();
    }
    else 
    {
        isOn = false;
        WiFi.mode(WIFI_OFF);
    }
}

void ESPnowController::update()
{
    if(isOn)
    {
        if(Mode->read() != CommunicationMode::EspNow)
        {
            isOn = false;
            sleepEspNow();
            return;
        }

        if(TransmitAlarm.ready())
            this->transmit(MessageService->read());
    }
    else if(Mode->read() == CommunicationMode::EspNow)
    {
        isOn = true;
        wakeUpEspNow();
    }
}

void ESPnowController::transmit(const Package& package)
{
    esp_err_t result = esp_now_send(adress, (uint8_t*)&package, sizeof(Package));

    if(result == ESP_OK)
    {
        ;
    }
    else
    {
        Serial.println("[ESP-NOW] Błąd nadawania!");
    }
}

void ESPnowController::sleepEspNow()
{
    esp_now_deinit();

    WiFi.mode(WIFI_OFF);

    Serial.println("[ESP-NOW] Moduł uśpiony (Wi-Fi OFF).");
    LogBuffer->push("[ESP-NOW] Modul uspiony.");
}

void ESPnowController::wakeUpEspNow()
{
    WiFi.mode(WIFI_STA);

    if(esp_now_init() != ESP_OK)
    {
        Serial.println("[ESP-NOW] Błąd inicjalizacji!");
        LogBuffer->push("[ESP-NOW] Błąd inicjalizacji!");
    }

    if (esp_now_add_peer(&peerInfo) != ESP_OK) {
        Serial.println("[ESP-NOW] Nie udało się dodać odbiornika!");
        LogBuffer->push("[ESP-NOW] Nie udało się dodać odbiornika!");
    }
    
    Serial.println("[ESP-NOW] Gotowe do pracy.");
}