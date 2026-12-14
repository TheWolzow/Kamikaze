#pragma once


// Структура настроек ПИДов
struct PIDConfig {
    // Внешний контур
    float rollP;
    float rollI;
    float rollD;
    float pitchP;
    float pitchI;
    float pitchD;
    
    // Внутренний контур
    float rollRateP;
    float rollRateI;
    float rollRateILim;
    float rollRateD;
    float pitchRateP;
    float pitchRateI;
    float pitchRateILim;
    float pitchRateD;
    float yawRateP;
    float yawRateI;
    float yawRateILim;
    float yawRateD;
};

void initSerialProtocol();
void updateSerialProtocol();
