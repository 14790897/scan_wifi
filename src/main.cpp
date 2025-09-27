#include <WiFi.h>

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("WiFi Scan Example");
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);
}

void loop() {
  Serial.println("Scanning...");
  unsigned long startTime = millis();
  int n = WiFi.scanNetworks();
  unsigned long endTime = millis();
  unsigned long scanDuration = endTime - startTime;
  Serial.print("Scan done in ");
  Serial.print(scanDuration);
  Serial.println(" ms");
  if (n == 0) {
    Serial.println("No networks found");
  } else {
    Serial.print(n);
    Serial.println(" networks found:");
    for (int i = 0; i < n; ++i) {
      Serial.print(i + 1);
      Serial.print(": ");
      Serial.print(WiFi.SSID(i));
      Serial.print(" (RSSI: ");
      Serial.print(WiFi.RSSI(i));
      Serial.print(")");
      Serial.println((WiFi.encryptionType(i) == WIFI_AUTH_OPEN) ? " [open]" : " [secured]");
      delay(10);
    }
  }
  Serial.println("");
  delay(5000); // 每5秒扫描一次
}