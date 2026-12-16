#include <WiFi.h>
#include <WebServer.h>

WebServer server(80);

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_AP);

  if (!WiFi.softAP("Biologger", "test12345")) {
    Serial.println("AP failed");
    return;
  }

  Serial.println(WiFi.softAPIP());

  server.on("/", []() {
    server.send(200, "text/plain", "Biologger online!");
  });

  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}