#include <WiFi.h>
#include <WiFiManager.h>
#include <PubSubClient.h>

WiFiClient espClient;
PubSubClient client(espClient);

int potPin = 34;
const char* mqttServer = "test.mosquitto.org";
const int mqttPort = 1883;

void reconnectMQTT() {
    while (!client.connected()) {
        Serial.print("Connexion MQTT...");
        if (client.connect("esp32_publisher")) {
            Serial.println("OK");
        } else {
            Serial.print("Failed ");
            Serial.println(client.state());
            delay(2000);
        }
    }
}

void setup() {
    Serial.begin(115200);
  
    WiFiManager wm;
    wm.autoConnect("ESP32-Publisher");

    Serial.println("WiFi connecté !");
    Serial.println(WiFi.localIP());

    client.setServer(mqttServer, mqttPort);

    pinMode(potPin, INPUT);
}

void loop() {
    if (!client.connected()) reconnectMQTT();
    client.loop();

    int value = analogRead(potPin);

    String payload = String(value);
    client.publish("capteur/pot", payload.c_str());

    Serial.println("Valeur envoyée : " + payload);

    delay(500);
}
