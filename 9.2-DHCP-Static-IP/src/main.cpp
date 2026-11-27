
// #include <WiFi.h>  // Wi-Fi library shamil karna

// const char* ssid = "Wokwi-GUEST"; // Wi-Fi network ka naam

// const char* password = "";        // Wokwi-GUEST ka password

// void setup() {

//   Serial.begin(115200);  // Serial Monitor start karna

//   WiFi.mode(WIFI_STA);   // Station mode activate karna

//   WiFi.begin(ssid, password); // Wi-Fi connection start karna

//   Serial.print("Connecting to WiFi");

//   while (WiFi.status() != WL_CONNECTED) {

//     delay(500);          // Aadha second wait karna

//     Serial.print(".");   // Connection progress show karna
//   }

//   Serial.println();

//   Serial.println("WiFi Connected!"); // Connection successful

//   Serial.print("IP Address: ");

//   Serial.println(WiFi.localIP()); // DHCP assigned IP show karna

// }

// void loop() {

//   // Koi repeated task nahi

// }

#include <WiFi.h>  // Wi-Fi library shamil karna

const char* ssid = "1092"; // Apne router ka Wi-Fi naam

const char* password = "12345678"; // Wi-Fi password

// Static IP configuration

IPAddress local_IP(192, 168, 1, 200); // ESP32 ka fixed IP

IPAddress gateway(192, 168, 1, 1); // Router ka IP

IPAddress subnet(255, 255, 255, 0); // Subnet mask

IPAddress primaryDNS(8, 8, 8, 8); // Primary DNS

void setup() {

  Serial.begin(115200); // Serial Monitor start karna

  WiFi.mode(WIFI_STA); // Station mode activate karna

  WiFi.config(local_IP, gateway, subnet, primaryDNS);
  // Manually IP configuration set karna

  WiFi.begin(ssid, password); // Router se connection start karna

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {

    delay(500); // Aadha second wait karna

    Serial.print("."); // Connection progress show karna
  }

  Serial.println();

  Serial.println("WiFi Connected!");

  Serial.print("Static IP Address: ");

  Serial.println(WiFi.localIP()); // Fixed IP display karna

}

void loop() {

  // Koi repeated task nahi

}

