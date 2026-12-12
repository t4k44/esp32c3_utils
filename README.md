# esp32c3_utils

ESP32-C3 プロジェクトで共通して使うユーティリティライブラリです。
WiFi 接続管理、MQTT 通信（TLS）、OTA、ロギング、起動ステータス通知、
ブザー、HTTP 取得のヘルパーを提供します。

PlatformIO プロジェクトの `lib/utils` にサブモジュールとして置く想定です。

```bash
git submodule add git@github.com:t4k44/esp32c3_utils.git lib/utils
```

## 依存ライブラリ

- ArduinoJson 7 系
- PubSubClient 2.8

`library.json` に依存を宣言しているので、通常は自動で解決されます。
利用側で明示する場合は `platformio.ini` の `lib_deps` に書いてください。

## 設定

`settings.h.template` を利用側プロジェクトの `include/settings.h` に
コピーして、WiFi と MQTT の認証情報などを記入してください。

```bash
cp lib/utils/settings.h.template include/settings.h
```

`settings.h` は認証情報を含むため、利用側で Git 管理外にしてください
（`.gitignore` に `include/settings.h` を追加）。

主な設定項目：

| マクロ | 内容 |
|---|---|
| `WIFI_SSID` / `WIFI_PASS` | WiFi の SSID とパスワード |
| `OTA_HOSTNAME` | OTA 用ホスト名（mDNS） |
| `OTA_PASSWORD` | 任意。定義すると OTA にパスワード認証が付く |
| `MQTT_BROKER` / `MQTT_PORT` | MQTT ブローカー（TLS、通常 8883） |
| `MQTT_CLIENT_ID` / `MQTT_CLIENT_PW` | MQTT のユーザー名とパスワード |
| `DEVICE_TYPE` / `DEVICE_ID` | MQTT トピックの接頭辞 |
| `BUZZER_PIN` | 任意。ブザーの GPIO（省略時 4） |
| `CURRENT_LOG_LEVEL` | ログレベル（`LOG_ERROR`〜`LOG_DEBUG`） |
| `LOG_TO_MQTT` / `LOG_TO_SERIAL` | ログの出力先 |

MQTT トピックは `DEVICE_TYPE/DEVICE_ID/{status,log,action,command}` です。

注意：

- MQTT は TLS 接続ですが、証明書検証は無効化しています
  （`WiFiClientSecure::setInsecure()`）。自宅 LAN／個人ブローカー前提です。
- `CURRENT_LOG_LEVEL` を `LOG_DEBUG` にすると、画面更新やボタン操作の
  たびに MQTT へログが流れます。通常運用は `LOG_INFO` 以下にしてください。

## 提供される機能

### wifi_helper

`maintainWiFiConnection()`：切断時に再接続を試行します（最大10秒ブロック）。

### mqtt_helper

- `connectMQTT()`：TLS＋認証で接続し、`MQTT_SUB_COMMAND` を購読します。
  再接続は5秒間隔に制限されます。
- `handleMQTT()`：再接続と受信処理。`loop()` から定期的に呼びます。
  受信コールバックは `mqttClient->setCallback()` で登録してください
  （`mqttClient` は `connectMQTT()` 実行後に生成されます）。
- `publishMQTT(topic, payload)`：送信できたら `true` を返します。
- `sendDeviceStatus()`：RSSI、稼働時間、空きヒープを `log` トピックへ送ります。

### log_helper

`logMessage(level, message)`：レベルでフィルタし、設定に応じて
MQTT（`log` トピックへ JSON）とシリアルへ出力します。
JSON の `level` は ERROR=1、WARN=2、INFO=3、DEBUG=4 です。

### boot_helper

`publishBootStatus()`：リセット理由、バージョン、ヒープ情報などを
`status` トピックへ送ります。MQTT 接続後に呼んでください。

### ota_helper

`setupOTA()` / `handleOTA()`：ArduinoOTA の初期化と処理です。

### tone_helper

`toneESP(freq, ms)`、`beepOK()`、`beepError()`：LEDC でブザーを鳴らします。

### http_helper

`fetchImage(url, buf, max_bytes)`：HTTP GET でデータをバッファへ取得します。

## ドキュメント生成

Doxygen で API ドキュメントを生成できます（GitHub Pages へ自動デプロイ）。

```bash
doxygen Doxyfile
```
