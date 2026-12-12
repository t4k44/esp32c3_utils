#pragma once

#include <WiFi.h>

/**
 * @brief Wi-Fiの接続状態を監視し、切断時に自動再接続を試行します。
 * @return 最終的なWi-Fi接続ステータス (wl_status_t)
 *         - WL_CONNECTED: 接続成功
 *         - それ以外: 接続失敗または試行中
 *
 * 現在の接続ステータスを確認し、切断されている場合は設定された資格情報
 * （WIFI_SSID, WIFI_PASS）を使用して再接続を開始します。
 *
 * 【動作仕様】
 * - タイムアウト: 再接続試行開始から最大10秒間、接続を待機します。
 * - ブロッキング: 接続待ちの間、100msごとのポーリングを行い、最大10秒間処理をブロックします。
 * - 失敗時の挙動: 10秒以内に接続できない場合でも、システムの再起動（ESP.restart）は行わず、
 *                呼び出し元へ処理を戻します。
 *
 * @note  loop() 内で定期的に呼び出すことで、ネットワークの継続性を維持することを想定しています。
 * @see   logMessage, WIFI_SSID, WIFI_PASS
 */
wl_status_t maintainWiFiConnection();
