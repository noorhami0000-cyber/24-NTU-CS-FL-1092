
#include <WiFi.h>  // ESP32 ki Wi-Fi library shamil karna

void setup() {

  Serial.begin(115200);       // Serial Monitor start karna

  WiFi.mode(WIFI_STA);        // ESP32 ko Station mode mein lana

  WiFi.disconnect();          // Purani Wi-Fi connection disconnect karna

  delay(1000);                // 1 second rukna

  Serial.println("Scanning WiFi networks...");

  int count = WiFi.scanNetworks();  // Wi-Fi networks scan karna aur count lena

  Serial.print("Total Networks Found: ");
  Serial.println(count);      // Total networks display karna

  for (int i = 0; i < count; i++) {

    Serial.print(i + 1);      // Network ka number print karna

    Serial.print(". ");

    Serial.print(WiFi.SSID(i)); // Wi-Fi ka naam print karna

    Serial.print(" | RSSI: ");

    Serial.print(WiFi.RSSI(i)); // Signal strength print karna

    Serial.print(" dBm | Channel: ");

    Serial.print(WiFi.channel(i)); // Wi-Fi channel print karna

    Serial.print(" | Security: ");

    Serial.println(WiFi.encryptionType(i)); // Security type print karna
  }

  WiFi.scanDelete();          // Scan ka temporary data delete karna
}

void loop() {
  // Is program mein dobara scanning nahi karni
}
