#pragma once

/**
 * @brief OTA (Over-The-Air) アップデート機能をセットアップします。
 *
 * ホスト名（OTA_HOSTNAME）の設定、OTA開始/終了/エラー時の
 * コールバック関数を登録し、OTAサービスを開始します。
 * settings.h に OTA_PASSWORD が定義されていればパスワード認証を有効にします。
 */
void setupOTA();

/**
 * @brief OTAアップデートの処理を実行します。
 *
 * ArduinoOTAライブラリのハンドル関数を呼び出し、
 * OTA通信を処理します。loop関数内で定期的に呼び出す必要があります。
 */
void handleOTA();
