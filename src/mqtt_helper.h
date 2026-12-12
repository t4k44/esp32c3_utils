#pragma once

#include "log_helper.h"
#include <PubSubClient.h>
#include <WiFi.h>
#include <settings.h>

// MQTTクライアント（mqtt_helper.cpp で生成される。connectMQTT() 前は nullptr）
extern PubSubClient* mqttClient;

/**
 * @brief MQTTブローカーへの接続を試行します。
 *
 * TLS（証明書検証なし）＋ユーザー名／パスワード認証で接続します。
 * 接続が確立されていない場合にのみ、5秒間隔で再接続を試み、
 * 成功時には MQTT_SUB_COMMAND をサブスクライブします。
 */
void connectMQTT();

/**
 * @brief 指定されたトピックとペイロードでMQTTメッセージをパブリッシュします。
 * @param topic パブリッシュするMQTTトピック。
 * @param payload パブリッシュするメッセージペイロード。
 * @return 送信できたら true。未接続などで送信できなければ false。
 */
bool publishMQTT(const String &topic, const String &payload);

/**
 * @brief MQTTクライアントのループ処理を実行します。
 *
 * 再接続と受信メッセージの処理を行います。loop() から定期的に呼び出してください。
 * 受信コールバックは mqttClient->setCallback() で登録します。
 */
void handleMQTT();

/**
 * @brief デバイスのステータス情報をMQTTでパブリッシュします。
 *
 * RSSI、稼働時間、ヒープメモリ情報などを含むJSON形式のペイロードを構築し、
 * MQTT_PUB_LOGトピックに送信します。
 */
void sendDeviceStatus();
