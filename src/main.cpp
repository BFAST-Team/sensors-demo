#include <Arduino.h>
#include <WiFi.h>
#include <WiFiAP.h>
#include <AsyncTCP.h>

#include "SensorService.h"

#define PIN_TRIG 18
#define PIN_ECHO 17
#define PIN_RAIN 1

static SensorService sensors(PIN_TRIG, PIN_ECHO, PIN_RAIN);
static AsyncClient client;

static bool connected;
static bool joined = false;

struct FloodData
{
    float waterLevel;
    uint32_t rain;
};

void setup()
{
    Serial.begin(115200);

    int scanCount = WiFi.scanNetworks();
    Serial.printf("Found %d networks:\n", scanCount);
    for (int i = 0; i < scanCount; i++)
    {
        Serial.printf("  %s\n", WiFi.SSID(i).c_str());
    }
    WiFi.scanDelete();

    Serial.println("Connecting to WiFi...");
    for (int i = 0; i < 20 && WiFi.status() != WL_CONNECTED; i++)
    {
        Serial.printf("Trying %d/20...\n", i + 1);
        // try connecting 20 times
        WiFi.begin("bfast-node f990a15c");
        delay(1000);
    }

    int status = WiFi.status();

    if (status == WL_CONNECTED)
    {
        Serial.printf("Connected to %s at %s\n", WiFi.SSID().c_str(), WiFi.localIP().toString().c_str());

        client.onConnect([](void *arg, AsyncClient *client)
                         { Serial.println("Connected to node"); });

        client.onDisconnect([](void *arg, AsyncClient *client)
                            { Serial.println("Disconnected from node"); });

        connected = client.connect(WiFi.gatewayIP().toString().c_str(), 241);
        joined = true;
    }
    else if (status == WL_CONNECT_FAILED)
    {
        Serial.printf("Failed to connect to %s", WiFi.SSID().c_str());
    }
    else
    {
        Serial.printf("Status was: %d", status);
    }
}

void loop()
{
    if (connected && joined)
    {
        struct FloodData floodData;
        floodData.waterLevel = sensors.readDistance();
        floodData.rain = sensors.readRain();
        Serial.printf("Level: %06.2f, Rain: %d\n", floodData.waterLevel, floodData.rain);
        client.write((const char *)&floodData, sizeof(FloodData));
    }

    delay(500);
    // Serial.printf("Distance: %.2fcm | Rain raw: %4d\n%", sensors.readDistance(), sensors.readRain());
    // delay(1000);
}
