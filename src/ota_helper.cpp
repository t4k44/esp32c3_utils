#include "ota_helper.h"

#include "log_helper.h"
#include <ArduinoOTA.h>
#include <settings.h>

void setupOTA() {
  ArduinoOTA.setHostname(OTA_HOSTNAME);
#ifdef OTA_PASSWORD
  ArduinoOTA.setPassword(OTA_PASSWORD);
#endif

  ArduinoOTA.onStart([]() { logMessage(LOG_INFO, "OTA開始"); });
  ArduinoOTA.onEnd([]() { logMessage(LOG_INFO, "OTA完了"); });
  ArduinoOTA.onError([](ota_error_t error) {
    logMessage(LOG_ERROR, "OTAエラー: " + String(error));
  });

  ArduinoOTA.begin();
  logMessage(LOG_INFO, "OTA準備完了");
}

void handleOTA() { ArduinoOTA.handle(); }
