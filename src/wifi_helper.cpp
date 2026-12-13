#include "wifi_helper.h"

#include "log_helper.h"
#include <settings.h>

wl_status_t maintainWiFiConnection() {
  if (WiFi.status() != WL_CONNECTED) {
    logMessage(LOG_WARN, "WiFi未接続。再接続を試行中...");
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    unsigned long timeout = millis();

    while (WiFi.status() != WL_CONNECTED && millis() - timeout < 10000) {
      delay(100);
    }

    if (WiFi.status() == WL_CONNECTED) {
      // ログは MQTT にも流れるため、SSID や MAC アドレスは出さない
      logMessage(LOG_INFO, "WiFi接続成功 IP: " + WiFi.localIP().toString() + " RSSI: " + String(WiFi.RSSI()));
    } else {
      logMessage(LOG_WARN, "WiFi未接続継続。再起動せずループ維持。");
    }
  }

  return WiFi.status();
}
