#pragma once

#include <Arduino.h>
#include <settings.h>

// ブザーの接続ピン。settings.h で定義すれば上書きできる
#ifndef BUZZER_PIN
#define BUZZER_PIN 4
#endif

/**
 * @brief 指定された周波数と期間でトーンを生成します。
 *
 * LEDCタイマーとチャンネルを設定し、指定された周波数でデューティサイクル50%のPWM信号を出力します。
 * @param freq トーンの周波数（Hz）。
 * @param duration_ms トーンを鳴らす期間（ミリ秒）。
 */
void toneESP(uint32_t freq, uint32_t duration_ms);

/**
 * @brief 成功を示す短いビープ音を鳴らします。
 */
void beepOK();

/**
 * @brief エラーを示すビープ音を鳴らします。
 */
void beepError();
