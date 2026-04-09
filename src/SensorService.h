#ifndef SENSORSERVICE_H
#define SENSORSERVICE_H

#include <Arduino.h>

class SensorService
{
private:
    // ultrasonic sensor
    int trigPin;
    int echoPin;
    float duration;
    float distance;

    // raindrop sensor
    int rainPin;
    int rain_raw;

public:
    SensorService(int sonicTrig, int sonicEcho, int rain);

    float readDistance();
    int readRain();
};

#endif