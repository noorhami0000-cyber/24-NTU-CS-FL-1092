#include <WiFi.h>
#include <WebServer.h>

// Wi-Fi Configuration (Wokwi)
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// Web Server on port 80
WebServer server(80);

// Root Route ("/") Handler
void handleRoot() {
  String html = R"(
  <!DOCTYPE html>
  <html>
  <head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>ESP32 Basic Web Server</title>
    <style>
      body {
        font-family: Arial, sans-serif;
        background: #f4f6f9;
        color: #1f2937;
        text-align: center;
        padding: 40px;
      }
      .card {
        max-width: 480px;
        margin: auto;
        background: #ffffff;
        padding: 24px;
        border-radius: 10px;
        box-shadow: 0 4px 12px rgba(0, 0, 0, 0.08);
      }
      h1 {
        color: #0f766e;
        margin-bottom: 10px;
      }
      .badge {
        display: inline-block;
        background: #ccfbf1;
        color: #115e59;
        padding: 6px 12px;
        border-radius: 999px;
        font-size: 14px;
        margin-top: 10px;
      }
    </style>
  </head>
  <body>
    <div class="card">
      <h1>ESP32 Basic Web Server</h1>
      <p>Hello! Your ESP32 HTTP server is running successfully.</p>
      <p><strong>Student:</strong> Shahnoor Zahid (1092)</p>
      <div class="badge">Status: Online</div>
    </div>
  </body>
  </html>
  )";

  server.send(200, "text/html", html);
}

// Optional Second Route ("/status")
void handleStatus() {
  String info = "ESP32 Basic Web Server is active. Uptime (ms): " + String(millis());
  server.send(200, "text/plain", info);
}

// 404 Route Handler
void handleNotFound() {
  server.send(404, "text/plain", "404: Page Not Found");
}

void setup() {
  Serial.begin(115200);
  delay(500);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // Register routes
  server.on("/", handleRoot);
  server.on("/status", handleStatus);
  server.onNotFound(handleNotFound);

  // Start HTTP server
  server.begin();
  Serial.println("Basic HTTP Web Server Started!");
}

void loop() {
  // Listen for incoming HTTP requests continuously
  server.handleClient();
}