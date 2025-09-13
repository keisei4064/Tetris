#include "DxLib.h"
#include "tetrimino.h"
#include "keyboard.h"
#include "game_table.h"
#include "next_mino.h"
#include "hold.h"
#include "status.h"
#include "time_and_score.h"
#include "sound.h"

#include <iostream>
#include <vector>

// 画面の大きさ   640 × 480
// 中心          320,240



    //_RPTN(_CRT_WARN, "[%d][%d] : x_out = %d, y_out = %d : n = %d\n", x, y, x_out, y_out, n);


int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    ChangeWindowMode(TRUE), DxLib_Init(), SetDrawScreen(DX_SCREEN_BACK); //ウィンドウモード変更と初期化と裏画面設定

    int count = 0;
    keyboard key_import;
    game_table player1_table;
    next_mino player1_next_mino;
    hold player1_hold;
    status player1_status;
    time_and_score player1_time_and_score(player1_status.get_time());
    bool can_hold = true;

    tile::load_tile_image();
    sound::load_sound_file();

    
    // フォントの初期設定
    SetFontThickness(8);
    SetFontSize(17);

    key_import.update();

    _RPT0(_CRT_WARN, "start\n");

    while (ScreenFlip() == 0 && ProcessMessage() == 0 && ClearDrawScreen() == 0 && !key_import.check_key_push(KEY_INPUT_ESCAPE)) {
        count++;
        key_import.update();
        player1_status.update();

        switch (player1_status.get_mode()) {
            case status::gamemode::STANDBY: {
                if (key_import.check_key_push(KEY_INPUT_SPACE)) {
                    player1_status.set_mode(status::gamemode::START);
                }
                // 表示
                player1_table.display();
                player1_next_mino.display();
                player1_hold.display();
                DrawBox(165, 190, 475, 290, GetColor(70, 220, 120), true);
                DrawString(0, 0, "STANDBY", GetColor(255, 255, 255));
                DrawString(255, 230, "\"SPACE\" START", GetColor(255, 255, 255));
                break;
            }
            case status::gamemode::START: {
                player1_table.reset();
                player1_next_mino.reset();
                player1_hold.reset();
                player1_status.reset();
                player1_time_and_score.reset();

                sound::play_start();

                player1_status.set_mode(status::gamemode::SERVE);
                break;
            }
            case status::gamemode::SERVE: {
                bool gameover;
                gameover = player1_table.serve_next_mino(player1_next_mino.mino_proceed());
                if (gameover) {
                    player1_status.set_mode(status::gamemode::GAMEOVER);

                    sound::play_gameover();
                }
                else {
                    player1_status.set_mode(status::gamemode::FALLING);
                }
                can_hold = true;
                player1_status.mino_count();

                // 表示
                DrawString(0, 0, "SERVE", GetColor(255, 255, 255));
                player1_table.display();
                player1_next_mino.display();
                player1_hold.display();
                break;
            }
            case status::gamemode::FALLING: {
                bool land;
                land = false;

                int push_count = 0;
                int long_pushed_key = key_import.get_key_long_push_number(push_count);
                bool if_succeed;
                static bool last_if_succeed = true;
                // 長押し
                if (push_count % 2 == 0) { // 0.秒周期
                    switch (long_pushed_key) {
                    case KEY_INPUT_A:
                        if_succeed = player1_table.mino_move_left();
                        if (if_succeed) {
                            sound::play_operate_shift();
                        }
                        else if (last_if_succeed == true) {
                            sound::play_invalid();
                        }
                        last_if_succeed = if_succeed;
                        break;
                    case KEY_INPUT_D:
                        if_succeed = player1_table.mino_move_right();
                        if (if_succeed) {
                            sound::play_operate_shift();
                        }
                        else if (last_if_succeed == true) {
                            sound::play_invalid();
                        }
                        last_if_succeed = if_succeed;
                        break;
                    case KEY_INPUT_S:
                        if_succeed = player1_table.mino_move_down();
                        if (if_succeed) {
                            sound::play_operate_shift();
                        }
                        else if (last_if_succeed == true) {
                            sound::play_invalid();
                        }
                        last_if_succeed = if_succeed;
                        break;
                    case -1:
                        last_if_succeed = false;
                        break;
                    }
                }

                // 1回押し
                switch (key_import.get_key_push_number())
                {
                case KEY_INPUT_A:
                    if (player1_table.mino_move_left()) {
                        sound::play_operate_shift();
                    }
                    else {
                        sound::play_invalid();
                    }
                    break;
                case KEY_INPUT_D:
                    if (player1_table.mino_move_right()) {
                        sound::play_operate_shift();
                    }
                    else {
                        sound::play_invalid();
                    }
                    break;
                case KEY_INPUT_S:
                    player1_table.mino_move_down();
                    break;
                case KEY_INPUT_SPACE:
                case KEY_INPUT_W:
                    player1_table.mino_move_harddrop();
                    land = true;
                    break;
                case KEY_INPUT_J:
                case KEY_INPUT_Q:
                    if (player1_table.mino_roll_left()) {
                        sound::play_operate_turn();
                    }
                    else {
                        sound::play_invalid();
                    }
                    break;
                case KEY_INPUT_K:
                case KEY_INPUT_E:
                    if (player1_table.mino_roll_right()) {
                        sound::play_operate_turn();
                    }
                    else {
                        sound::play_invalid();
                    }
                    break;

                case KEY_INPUT_LSHIFT:
                    if (can_hold) {
                        _RPT0(_CRT_WARN, "hold\n");
                        if (!player1_hold.if_have()) {
                            _RPT0(_CRT_WARN, "1st hold\n");
                            player1_status.set_mode(status::gamemode::SERVE);
                        }
                        tetrimino hold_mino = player1_table.hold(player1_hold.get_hold_mino(), player1_hold.if_have());
                        player1_hold.set_hold_mino(hold_mino);
                        can_hold = false;

                        sound::play_hold();
                    }
                    else {
                        sound::play_invalid();
                    }

                    break;
                }


                if (key_import.get_key_push_number() != KEY_INPUT_LSHIFT) { // ホールドの時は更新しない
                    player1_table.update(player1_status.get_drop_cycle(), land);
                }

                if (land) {
                    _RPT0(_CRT_WARN, "land\n");
                    player1_status.set_mode(status::gamemode::LAND);
                }

                // 表示
                DrawString(0, 0, "FALLING", GetColor(255, 255, 255));
                player1_table.display();
                player1_next_mino.display();
                player1_hold.display();

                sound::play_technotoris();
                break;
            }
            case status::gamemode::LAND: {
                int num_erace_line;
                num_erace_line = player1_table.erace();
                player1_status.set_mode(status::gamemode::SERVE);
                player1_time_and_score.add_score(100 * num_erace_line);

                // 表示
                DrawString(0, 0, "LAND", GetColor(255, 255, 255));
                player1_table.display();
                player1_next_mino.display();
                player1_hold.display();

                if (num_erace_line != 0) {
                    sound::play_erace();
                }
                else {
                    sound::play_land();
                }
                break;
            }
            case status::gamemode::GAMEOVER: {
                if (key_import.check_key_push(KEY_INPUT_SPACE)) {
                    player1_status.set_mode(status::gamemode::START);
                }

                // 表示
                player1_table.display();
                player1_next_mino.display();
                player1_hold.display();
                DrawBox(165, 190, 475, 290, GetColor(180, 110, 180), true);
                DrawString(0, 0, "GAMEOVER", GetColor(255, 255, 255));
                SetFontSize(30);
                DrawString(200, 215, "G A M E O V E R", GetColor(255, 40, 40));
                SetFontSize(17);
                DrawString(255, 255, "\"SPACE\" RETRY", GetColor(255, 255, 255));

                break;
            }
            case status::gamemode::PAUSE: {
                break;
            }
        }    
        player1_time_and_score.display();
        DrawFormatString(0, 400, GetColor(255, 255, 255), "mino_num : %4d", player1_status.get_mino_count());
        DrawFormatString(0, 415, GetColor(255, 255, 255), "drop_cycle : %2d", player1_status.get_drop_cycle());
    }


    DxLib_End(); // DXライブラリ終了処理
    return 0;
}
