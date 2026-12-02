
#include <WiFi.h>

// Wokwi Wi-Fi credentials
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// Static IP configuration
IPAddress local_IP(10, 10, 0, 50);
IPAddress gateway(10, 10, 0, 1);
IPAddress subnet(255, 255, 255, 0);

// DNS configuration
IPAddress primaryDNS(8, 8, 8, 8);
IPAddress secondaryDNS(8, 8, 4, 4);

void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("ESP32 Static IP Homework");

  // Step 1: Set Station Mode
  WiFi.mode(WIFI_STA);

  // Step 2: Configure Static IP
  Serial.println("Configuring Static IP...");

  if (!WiFi.config(local_IP, gateway, subnet,
                   primaryDNS, secondaryDNS)) {
    Serial.println("Static IP Configuration Failed!");
    return;
  }

  Serial.println("Static IP Configuration Applied!");

  // Step 3: Connect to Wi-Fi
  Serial.println("Connecting to WiFi...");

  WiFi.begin(ssid, password);

  // Step 4: Wait for connection
  int attempts = 0;

  while (WiFi.status() != WL_CONNECTED && attempts < 40) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  Serial.println();

  // Step 5: Display network information
  if (WiFi.status() == WL_CONNECTED) {

    Serial.println("WiFi Connected Successfully!");
    Serial.println();
    Serial.println("Network Configuration:");

    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    Serial.print("Gateway: ");
    Serial.println(WiFi.gatewayIP());

    Serial.print("Subnet Mask: ");
    Serial.println(WiFi.subnetMask());

    Serial.print("Primary DNS: ");
    Serial.println(WiFi.dnsIP(0));

    Serial.print("Secondary DNS: ");
    Serial.println(WiFi.dnsIP(1));

  } else {
    Serial.println("WiFi Connection Failed!");
    Serial.println("Check Wokwi network configuration.");
  }
}

void loop() {

  // Monitor Wi-Fi connection status
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi Disconnected!");
    delay(2000);
  }
}
