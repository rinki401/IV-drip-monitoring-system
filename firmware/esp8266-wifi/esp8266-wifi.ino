#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <SoftwareSerial.h>
#include "config.h" // Secret credentials include kiye

// Software Serial pins for communication with Arduino Uno
// ESP8266 RX = D2 (Connect to Arduino TX)
// ESP8266 TX = D3 (Connect to Arduino RX)
SoftwareSerial espSerial(D2, D3);

WiFiClient espClient;
PubSubClient mqttClient(espClient);

void setup() {
  Serial.begin(115200);   // Debugging ke liye PC terminal par
  espSerial.begin(9600);  // Arduino ke sath communication speed
  
  setupWiFi();
  mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
}

void loop() {
  if (!mqttClient.connected()) {
    reconnectMQTT();
  }
  mqttClient.loop();

  // Arduino se data read karne ka logic
  if (espSerial.available()) {
    String dataString = espSerial.readStringUntil('\n');
    dataString.trim();
    
    processAndPublish(dataString);
  }
}

// Function to connect to Wi-Fi Network
void setupWiFi() {
  delay(10);
  Serial.print("\nConnecting to ");
  Serial.println(WIFI_SSID);
  
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");
}

// Function to reconnect to MQTT Broker if connection drops
void reconnectMQTT() {
  while (!mqttClient.connected()) {
    Serial.print("Attempting MQTT connection...");
    String clientId = "ESP8266Client-" + String(random(0xffff), HEX);
    
    if (mqttClient.connect(clientId.c_str())) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.print(mqttClient.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

// Function to parse Arduino data and publish over MQTT
void processAndPublish(String data) {
  if (data.startsWith("LEVEL:")) {
    String levelVal = data.substring(6);
    mqttClient.publish(MQTT_TOPIC_LEVEL, levelVal.c_str());
    Serial.println("Published Level: " + levelVal + "%");
  } 
  else if (data.equals("ALERT:CRITICAL")) {
    mqttClient.publish(MQTT_TOPIC_ALERT, "CRITICAL_LOW");
    Serial.println("Alert Published: IV Drip is empty!");
  }
}