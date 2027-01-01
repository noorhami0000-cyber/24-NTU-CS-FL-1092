#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const char* ssid = "Wokwi-GUEST";
const char* password = "";

const char* mqtt_server = "192.168.1.12";
const int mqtt_port = 1883;

const char* topic_temp = "home/lab1/temp";
const char* topic_hum  = "home/lab1/hum";

WiFiClient espClient;
PubSubClient mqtt(espClient);

String tempVal = "--";
String humVal = "--";

void drawOLED() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("MQTT Subscriber");
  display.drawLine(0, 12, 128, 12, SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(0, 22);
  display.print("T: ");
  display.print(tempVal);
  display.println("C");

  display.setCursor(0, 44);
  display.print("H: ");
  display.print(humVal);
  display.println("%");
  display.display();
}

void callback(char* topic, byte* payload, unsigned int length) {
  String msg = "";
  for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];

  if (String(topic) == topic_temp) tempVal = msg;
  else if (String(topic) == topic_hum) humVal = msg;

  Serial.print(topic);
  Serial.print(" -> ");
  Serial.println(msg);
  drawOLED();
}

void reconnectMQTT() {
  while (!mqtt.connected()) {
    Serial.print("Connecting to MQTT...");
    if (mqtt.connect("ESP32_Subscriber_01")) {
      Serial.println("Connected!");
      mqtt.subscribe(topic_temp);
      mqtt.subscribe(topic_hum);
    } else {
      Serial.print("Failed: ");
      Serial.println(mqtt.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED init failed");
    while (true);
  }
  drawOLED();

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");

  mqtt.setServer(mqtt_server, mqtt_port);
  mqtt.setCallback(callback);
}

void loop() {
  if (!mqtt.connected()) reconnectMQTT();
  mqtt.loop();
}