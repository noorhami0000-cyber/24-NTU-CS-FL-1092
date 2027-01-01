#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";

const char* mqtt_server = "192.168.1.12";
const int mqtt_port = 1883;

const char* topic_temp = "home/lab1/temp";
const char* topic_hum  = "home/lab1/hum";

#define DHT_PIN 19
#define DHT_TYPE DHT22
DHT dht(DHT_PIN, DHT_TYPE);

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
WiFiClient espClient;
PubSubClient mqtt(espClient);

void showText(const String& line1, const String& line2 = "") {
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.println(line1);
  oled.setCursor(0, 20);
  oled.println(line2);
  oled.display();
}

void reconnectMQTT() {
  while (!mqtt.connected()) {
    Serial.print("Connecting to MQTT...");
    showText("MQTT connecting...", mqtt_server);
    if (mqtt.connect("ESP32_Publisher_01")) {
      Serial.println("Connected!");
      showText("MQTT connected");
    } else {
      Serial.print("Failed. State: ");
      Serial.println(mqtt.state());
      showText("MQTT failed", "state " + String(mqtt.state()));
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  Wire.begin(21, 22);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED init failed!");
  }
  showText("Booting...");

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  showText("WiFi connecting...", ssid);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");
  showText("WiFi connected", WiFi.localIP().toString());
  delay(1000);

  mqtt.setServer(mqtt_server, mqtt_port);
  reconnectMQTT();
}

void loop() {
  if (!mqtt.connected()) {
    reconnectMQTT();
  }
  mqtt.loop();

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT22 reading failed!");
    showText("DHT read failed");
    delay(2000);
    return;
  }

  char tempString[10];
  char humString[10];
  dtostrf(temperature, 4, 1, tempString);
  dtostrf(humidity, 4, 1, humString);

  mqtt.publish(topic_temp, tempString);
  mqtt.publish(topic_hum, humString);

  Serial.printf("Temperature: %s | Humidity: %s\n", tempString, humString);
  showText(String("Temp: ") + tempString + " C", String("Hum:  ") + humString + " %");

  delay(5000);
}