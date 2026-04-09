#include "SensorService.h"

SensorService::SensorService(int sonicTrig, int sonicEcho, int rain)
{
    trigPin = sonicTrig;
    echoPin = sonicEcho;
    rainPin = rain;

    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);
}

float SensorService::readDistance()
{
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    duration = pulseIn(echoPin, HIGH);
    distance = (duration * 0.0343) / 2;

    return distance;
}

int SensorService::readRain()
{
    rain_raw = analogRead(rainPin);
    return rain_raw;
}
