// 第15回：クラスを使わずに書いた出発点
//
// 第15回で作る LED / Motor / Sensor / IMU / FlightMode の仕事を、
// わざとクラスを1つも使わずに、グローバル変数と関数だけで書いてある。
// 動きはこれで完成している。演習では、動きを変えずにこれをクラスに組み直す。
//
// どの変数と関数をどのクラスに持たせるか、どんなメンバ関数にするか、
// 継承をどう使うかは、すべて自分で決める（ここには答えを書いていない）。

#include <Arduino.h>

// ---------------------------------------------------------------
// LED の仕事：点ける・消す・反転する。今点いているかを覚えておく
// ---------------------------------------------------------------

const int LED_PIN = LED_BUILTIN;  // 内蔵LED
bool ledState = false;

/**
 * @brief LEDを点灯する
 */
void ledOn() {
    ledState = true;
    digitalWrite(LED_PIN, HIGH);
}

/**
 * @brief LEDを消灯する
 */
void ledOff() {
    ledState = false;
    digitalWrite(LED_PIN, LOW);
}

/**
 * @brief LEDの点灯と消灯を入れ替える
 */
void ledToggle() {
    if (ledState) {
        ledOff();
    } else {
        ledOn();
    }
}

// ---------------------------------------------------------------
// Motor の仕事：速さ（0〜100）を指示する・止める。範囲外の値は丸める
// ---------------------------------------------------------------

const int MOTOR_PIN = 24;  // モータ（つないでいない）
int motorSpeed = 0;

/**
 * @brief モータの速さを指示する
 * @param speed 速さ(0〜100)。範囲外の値は端に丸める
 */
void motorSetSpeed(int speed) {
    if (speed < 0) {
        speed = 0;
    }
    if (speed > 100) {
        speed = 100;
    }

    motorSpeed = speed;
    analogWrite(MOTOR_PIN, motorSpeed * 255 / 100);
}

/**
 * @brief モータを止める
 */
void motorStop() {
    motorSetSpeed(0);
}

// ---------------------------------------------------------------
// IMU の仕事：読み直すたびに姿勢（ロール・ピッチ・ヨー）を新しくする
// Sensor の仕事：「読み直す」をどのセンサにも共通の手順にする
//   （この版にはセンサが IMU しかないので、まだ形になっていない）
// ---------------------------------------------------------------

float roll = 0.0f;
float pitch = 0.0f;
float yaw = 0.0f;

/**
 * @brief 姿勢を読み直す
 */
void imuUpdate() {
    // 実機では姿勢センサから読み取る。ここでは値が動く様子だけを作っている
    roll += 0.5f;
    pitch += 0.2f;
    yaw += 0.1f;
}

// ---------------------------------------------------------------
// FlightMode の仕事：今の状態を MANUAL / AUTO / LANDING のどれかに限る
// ---------------------------------------------------------------

// この版では int で持っているので、0〜2 以外の値も入ってしまう
const int MODE_MANUAL = 0;
const int MODE_AUTO = 1;
const int MODE_LANDING = 2;

int mode = MODE_MANUAL;

/**
 * @brief モード名を返す
 * @param mode 飛行モード
 * @return 表示用の文字列
 */
const char* modeName(int mode) {
    switch (mode) {
    case MODE_MANUAL:
        return "MANUAL";

    case MODE_AUTO:
        return "AUTO";

    case MODE_LANDING:
        return "LANDING";
    }

    return "UNKNOWN";
}

// ---------------------------------------------------------------
// まとめ役の仕事：センサを読み直し、モードに合わせてLEDとモータを動かし、
// 10周ごとにモードを進める
// ---------------------------------------------------------------

/**
 * @brief 10周ごとにモードを進める（実機ではスイッチや通信で切り替える）
 */
void advanceMode() {
    static int ticks = 0;

    ticks++;
    if (ticks < 10) {
        return;
    }

    ticks = 0;

    switch (mode) {
    case MODE_MANUAL:
        mode = MODE_AUTO;
        break;

    case MODE_AUTO:
        mode = MODE_LANDING;
        break;

    case MODE_LANDING:
        mode = MODE_MANUAL;
        break;
    }

    Serial.print("mode -> ");
    Serial.println(modeName(mode));
}

void setup() {
    Serial.begin(115200);
    delay(1000);

    pinMode(LED_PIN, OUTPUT);
    ledOff();
    motorStop();

    Serial.print("mode -> ");
    Serial.println(modeName(mode));
}

void loop() {
    imuUpdate();

    // 状態によってふるまいを変える
    switch (mode) {
    case MODE_MANUAL:
        ledOff();
        motorStop();
        break;

    case MODE_AUTO:
        ledOn();
        motorSetSpeed(50);
        break;

    case MODE_LANDING:
        ledToggle();
        motorStop();
        break;
    }

    Serial.print(modeName(mode));
    Serial.print("  roll=");
    Serial.println(roll);

    advanceMode();
    delay(200);
}
