#include "keyboard.h"
#include "DxLib.h"

void keyboard::update() {
    char tmpKey[256]; // 現在のキーの入力状態を格納する
    GetHitKeyStateAll(tmpKey); // 全てのキーの入力状態を得る
    for (int i = 0; i < 256; i++) {
        if (tmpKey[i] != 0) { // i番のキーコードに対応するキーが押されていたら
            m_key_condition[i]++;     // 加算
        }
        else {              // 押されていなければ
            m_key_condition[i] = 0;   // 0にする
        }
    }

}

const bool keyboard::check_key_push(const int key_code) {
    return m_key_condition[key_code] > 0;
}

const int keyboard::get_key_push_number() {
    int number = -1;

    for (int i = 0; i < 256; i++) {
        if (m_key_condition[i] == 1) {
            number = i;
        }
    }
    return number;
}

const int keyboard::get_key_long_push_number(int& push_count) {
    int number = -1;
    push_count = 0;
    int border_long_push_count = 5;
    for (int i = 0; i < 256; i++) {
        if (m_key_condition[i] > border_long_push_count && m_key_condition[i] > push_count) {
            push_count = m_key_condition[i];
            number = i;
        }
        if (m_key_condition[i] == 1) {
            number = -1;
            push_count = 0;
            break;
        }
    }
    return number;
}