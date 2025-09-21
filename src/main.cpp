#include <Arduino.h>
#include <WiFi.h>

const char* SSID = "Wokwi-GUEST";
const char* PASSWORD = "";

WiFiServer server(80);

const int LED_PIN = 2;

void connectWiFi();

void setup()
{
    Serial.begin(115200);
    pinMode(LED_PIN, OUTPUT);

    connectWiFi();
    server.begin();
}

void loop()
{
    WiFiClient client = server.available();
    if (client)
    {
        Serial.println("New Client.");

        int status = digitalRead(LED_PIN);
        digitalWrite(LED_PIN, status == HIGH ? LOW : HIGH);

        String text_status = status == HIGH ? "OFF" : "ON";
        Serial.printf("LED %s", text_status);
        Serial.println();

        client.println("HTTP/1.1 200 OK");
        client.println("Content-type:text/html");
        client.println();

        client.printf("LED on pin %d %s.", LED_PIN, text_status);
    }
    delay(1500);
}

void connectWiFi()
{
    Serial.print("Connecting to ");
    Serial.println(SSID);

    WiFi.begin(SSID, PASSWORD, 6);

    int dots = 0;
    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
        dots++;
        if (dots % 3 == 0) Serial.println();
    }

    Serial.println();
    Serial.println("WiFi connected.");
    Serial.println("IP address: ");
    Serial.printf("- ", WiFi.localIP());
    Serial.println();
    Serial.printf("- http://localhost:8180/");
}