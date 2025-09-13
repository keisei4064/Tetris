#pragma once

#include <vector>

#include "object_display.h"
#include "tile.h"
#include "tetrimino.h"
#include "tile_table.h"

class game_table : public object_display
{
private:
	const static int WIDTH = 10;
	const static int HEIGHT = 24;
	const static int TILE_SIZE = 20;
	const int COORDINATE_X = 220, COORDINATE_Y = 40; // 左上

	tile_table m_table;
	tetrimino m_drop_mino;

public:
	game_table();
	virtual void display();
	// もろもろ更新
	//	drop_cycle	ミノの落ちる周期
	//	land	着地したら真を返す
	void update(int drop_cycle, bool& land);
	// ミノを下に1マス移動
	//	戻り値	成功:真　失敗:偽
	bool mino_move_down();
	// ミノを右に1マス移動
	//	戻り値	成功:真　失敗:偽
	bool mino_move_right();
	// ミノを左に1マス移動
	//	戻り値	成功:真　失敗:偽
	bool mino_move_left();
	// ハードドロップ
	void mino_move_harddrop();
	// ミノを右に回転
	//	戻り値	成功:真　失敗:偽
	bool mino_roll_right();
	// ミノを左に回転
	//	戻り値	成功:真　失敗:偽
	bool mino_roll_left();
	// ホールド
	//	serve_mino	サーブするミノ
	//	サーブするのか否か
	//	戻り値		ホールドするミノ
	tetrimino hold(tetrimino serve_mino, bool if_serve);

	// 消える段があったら消す
	//  戻り値	消えた列の数
	int erace();
	// 全てのタイルをクリア
	void reset();
	// 次のミノを出す
	//	next_mino 次に出すミノ
	//	戻り値	ゲームオーバーで真
	bool serve_next_mino(tetrimino next_mino);

private:
	bool check_erace();
	bool check_tetris();
	bool check_Tspin();
};
