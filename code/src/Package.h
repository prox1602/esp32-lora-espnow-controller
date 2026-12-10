#pragma once

struct RadioSetting
{
    float Frequency;
    int8_t Power;
    uint8_t sf;
    float bw;

    bool operator ==(const RadioSetting &a)
    {
        if((this->Frequency == a.Frequency) && (this->Power == a.Power)
            && (this->sf == a.sf) && (this->bw == a.bw))
            return true;
        else return false;
    }

    bool operator !=(const RadioSetting &a)
    {
        return !(*this==a);
    }
};

struct Package
{
    int16_t channels[16];
};

enum class CommunicationMode
{
    None, EspNow, Radio
};