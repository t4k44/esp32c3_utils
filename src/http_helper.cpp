#include "http_helper.h"

#include "log_helper.h"
#include <HTTPClient.h>
#include <WiFi.h>

uint32_t fetchImage(const char* url, uint8_t* dst_buf, uint32_t max_bytes) {
  if (dst_buf == nullptr) {
    logMessage(LOG_ERROR, "fetchImage: destination buffer is null");
    return 0;
  }

  HTTPClient http;
  if (!http.begin(url)) {
    logMessage(LOG_ERROR, "fetchImage: http.begin failed");
    return 0;
  }

  int httpCode = http.GET();
  if (httpCode != HTTP_CODE_OK) {
    logMessage(LOG_ERROR, "fetchImage: HTTP GET failed code=" + String(httpCode));
    http.end();
    return 0;
  }

  int contentLen = http.getSize();
  if (contentLen != (int)max_bytes) {
    // サイズ不一致でも受け取れるだけ受け取る
    logMessage(LOG_WARN, "fetchImage: expected " + String(max_bytes) +
                             " bytes, got " + String(contentLen));
  }

  auto* stream = http.getStreamPtr();  // コアの版で戻り値型が違うため auto
  if (stream == nullptr) {
    http.end();
    return 0;
  }

  uint32_t received   = 0;
  uint32_t timeout_ms = 5000;
  uint32_t t0         = millis();

  while (received < max_bytes && (millis() - t0) < timeout_ms) {
    if (stream->available()) {
      int n = stream->readBytes(dst_buf + received, max_bytes - received);
      if (n > 0) {
        received += n;
        t0 = millis();  // データが来ている間はタイムアウトをリセット
      }
    }
    yield();
  }

  http.end();
  return received;
}
