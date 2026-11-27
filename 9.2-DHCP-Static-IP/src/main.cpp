
#include <WiFi.h>  // Wi-Fi library shamil karna

const char* ssid = "Wokwi-GUEST"; // Wi-Fi network ka naam

const char* password = "";        // Wokwi-GUEST ka password

void setup() {

  Serial.begin(115200);  // Serial Monitor start karna

  WiFi.mode(WIFI_STA);   // Station mode activate karna

  WiFi.begin(ssid, password); // Wi-Fi connection start karna

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);          // Aadha second wait karna

    Serial.print(".");   // Connection progress show karna
  }

  Serial.println();

  Serial.println("WiFi Connected!"); // Connection successful

  Serial.print("IP Address: ");

  Serial.println(WiFi.localIP()); // DHCP assigned IP show karna

}

void loop() {

  // Koi repeated task nahi

}
