#pragma once

#include <vector>
#include "random.h"
#include "tile.h"
#include "tile_table.h"

class tetrimino
{
public:
	enum class mino_type {
		I,
		O,
		T,
		L,
		J,
		S,
		Z,
		NUM,
	};

	enum class direction {
		UP,
		RIGHT,
		DOWN,
		LEFT,
	};

private:
	mino_type m_type;
	tile::tile_status m_color;
	direction m_dir;
	int m_pos_x, m_pos_y;
	int m_drop_count;
	tile_table& m_table;

	int m_total_operate_num;
	int m_total_roll_count;
	direction m_last_dir;
	int m_land_forgiven_drop_count;
	int m_land_forgiven_roll_count;
	const int LAND_FORGIVEN_DROP_COUNT = 5;
	const int LAND_FORGIVEN_ROLL_COUNT = 5;

	static const bool tiles_kind[static_cast<int>(mino_type::NUM)][4][4][4]; // [mino_type][direction][横][縦]

public:
	tetrimino(tile_table& table, mino_type type = static_cast<mino_type>(random_int(0, static_cast<int>(mino_type::NUM) - 1)));
	void operator=(tetrimino other);

private:

	// 指定したテーブルの位置に指定した向きでこのミノを移動できるか否か
	//  pos_x	x座標
	//  pos_x	y座標
	//  dir		ミノの向き
	//  戻り値	可能なら真 不可能なら偽
	bool check_possible_change_pos_dir(int pos_x, int pos_y, direction dir);

	// 現在のこのミノのタイプに対応する色にm_colorをセットする
	void decide_color_from_type();

public:
	// m_table の現在このミノがいるタイルをこのミノの色に変更する
	void register_table();

	// m_table の現在このミノがいるタイルを NONE に変更する
	void unregister_table();

	// テーブルにおけるミノの位置と向きを変更する
	//  pos_x	移動後のx座標
	//  pos_x	移動後のy座標
	//  dir		変更後のこのミノの向き
	//  戻り値	成功:真 失敗:偽
	bool change_pos_dir(int pos_x, int pos_y, direction dir);

	// drop_cycle の周期で落とす
	//	戻り値	着地したとき真
	bool drop(int drop_cycle);

	// このミノを落とす
	//	pos_x	落とし始める位置のx座標
	//	pos_y	落とし始める位置のy座標
	//	戻り値	ゲームオーバーで真
	bool start_drop(u_int pos_x, u_int pos_y);

	// 戻り値	m_pos_x
	const int get_pos_x();

	// 戻り値	m_pos_y
	const int get_pos_y();

	// 戻り値	m_dir
	const direction get_dir();

	const mino_type get_type();

	// ランダムで新しいミノにする
	void make_new_random_mino();
};
