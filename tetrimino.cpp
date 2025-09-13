#include "tetrimino.h"
#include <random>
#include <vector>
#include "random.h"
#include "tile.h"


#include "DxLib.h"

// [ミノのタイプ][ミノの向き][y][x]
const bool tetrimino::tiles_kind[static_cast<int>(tetrimino::mino_type::NUM)][4][4][4] = {
	// I
	{
		{ // UP
			{ 0, 0, 0, 0 },
			{ 1, 1, 1, 1 },
			{ 0, 0, 0, 0 },
			{ 0, 0, 0, 0 }
		},
		{ // RIGHT
			{ 0, 1, 0, 0 },
			{ 0, 1, 0, 0 },
			{ 0, 1, 0, 0 },
			{ 0, 1, 0, 0 }
		},
		{ // DOWN
			{ 0, 0, 0, 0 },
			{ 0, 0, 0, 0 },
			{ 1, 1, 1, 1 },
			{ 0, 0, 0, 0 }
		},
		{ // LEFT
			{ 0, 0, 1, 0 },
			{ 0, 0, 1, 0 },
			{ 0, 0, 1, 0 },
			{ 0, 0, 1, 0 }
		}
	},
	// O
	{
		{ // UP
			{ 0, 0, 0, 0 },
			{ 0, 1, 1, 0 },
			{ 0, 1, 1, 0 },
			{ 0, 0, 0, 0 }
		},
		{ // RIGHT
			{ 0, 0, 0, 0 },
			{ 0, 1, 1, 0 },
			{ 0, 1, 1, 0 },
			{ 0, 0, 0, 0 }
		},
		{ // DOWN
			{ 0, 0, 0, 0 },
			{ 0, 1, 1, 0 },
			{ 0, 1, 1, 0 },
			{ 0, 0, 0, 0 }
		},
		{ // LEFT
			{ 0, 0, 0, 0 },
			{ 0, 1, 1, 0 },
			{ 0, 1, 1, 0 },
			{ 0, 0, 0, 0 }
		}
	},
	// T
	{
		{ // UP
			{ 0, 0, 0, 0 },
			{ 1, 1, 1, 0 },
			{ 0, 1, 0, 0 },
			{ 0, 0, 0, 0 }
		},
		{ // RIGHT
			{ 0, 1, 0, 0 },
			{ 0, 1, 1, 0 },
			{ 0, 1, 0, 0 },
			{ 0, 0, 0, 0 }
		},
		{ // DOWN
			{ 0, 1, 0, 0 },
			{ 1, 1, 1, 0 },
			{ 0, 0, 0, 0 },
			{ 0, 0, 0, 0 }
		},
		{ // LEFT
			{ 0, 1, 0, 0 },
			{ 1, 1, 0, 0 },
			{ 0, 1, 0, 0 },
			{ 0, 0, 0, 0 }
		}
	},
	// L
	{
		{ // UP
			{ 0, 0, 0, 0 },
			{ 1, 1, 1, 0 },
			{ 1, 0, 0, 0 },
			{ 0, 0, 0, 0 }
		},
		{ // RIGHT
			{ 0, 1, 0, 0 },
			{ 0, 1, 0, 0 },
			{ 0, 1, 1, 0 },
			{ 0, 0, 0, 0 }
		},
		{ // DOWN
			{ 0, 0, 1, 0 },
			{ 1, 1, 1, 0 },
			{ 0, 0, 0, 0 },
			{ 0, 0, 0, 0 }
		},
		{ // LEFT
			{ 1, 1, 0, 0 },
			{ 0, 1, 0, 0 },
			{ 0, 1, 0, 0 },
			{ 0, 0, 0, 0 }
		}
	},
	// J
	{
		{ // UP
			{ 0, 0, 0, 0 },
			{ 1, 1, 1, 0 },
			{ 0, 0, 1, 0 },
			{ 0, 0, 0, 0 }
		},
		{ // RIGHT
			{ 0, 1, 1, 0 },
			{ 0, 1, 0, 0 },
			{ 0, 1, 0, 0 },
			{ 0, 0, 0, 0 }
		},
		{ // DOWN
			{ 1, 0, 0, 0 },
			{ 1, 1, 1, 0 },
			{ 0, 0, 0, 0 },
			{ 0, 0, 0, 0 }
		},
		{ // LEFT
			{ 0, 1, 0, 0 },
			{ 0, 1, 0, 0 },
			{ 1, 1, 0, 0 },
			{ 0, 0, 0, 0 }
		}
	},
	// S
	{
		{ // UP
			{ 0, 0, 0, 0 },
			{ 0, 1, 1, 0 },
			{ 1, 1, 0, 0 },
			{ 0, 0, 0, 0 }
		},
		{ // RIGHT
			{ 0, 1, 0, 0 },
			{ 0, 1, 1, 0 },
			{ 0, 0, 1, 0 },
			{ 0, 0, 0, 0 }
		},
		{ // DOWN
			{ 0, 1, 1, 0 },
			{ 1, 1, 0, 0 },
			{ 0, 0, 0, 0 },
			{ 0, 0, 0, 0 }
		},
		{ // LEFT
			{ 1, 0, 0, 0 },
			{ 1, 1, 0, 0 },
			{ 0, 1, 0, 0 },
			{ 0, 0, 0, 0 }
		}
	},
	// Z
	{
		{ // UP
			{ 0, 0, 0, 0 },
			{ 1, 1, 0, 0 },
			{ 0, 1, 1, 0 },
			{ 0, 0, 0, 0 }
		},
		{ // RIGHT
			{ 0, 0, 1, 0 },
			{ 0, 1, 1, 0 },
			{ 0, 1, 0, 0 },
			{ 0, 0, 0, 0 }
		},
		{ // DOWN
			{ 1, 1, 0, 0 },
			{ 0, 1, 1, 0 },
			{ 0, 0, 0, 0 },
			{ 0, 0, 0, 0 }
		},
		{ // LEFT
			{ 0, 1, 0, 0 },
			{ 1, 1, 0, 0 },
			{ 1, 0, 0, 0 },
			{ 0, 0, 0, 0 }
		}
	},
};

tetrimino::tetrimino(tile_table& table, mino_type type)
	: m_table(table) 
{
	m_type = type;
	m_dir = direction::UP;
	m_pos_x = 0;
	m_pos_y = 0;
	m_drop_count = 0;

	decide_color_from_type();
}

void tetrimino::operator=(tetrimino other) {
	m_type = other.m_type;
	m_dir = other.m_dir;

	decide_color_from_type();

	//m_status = other.m_status;
	//m_drop_count = other.m_drop_count;
	//m_pos_x = other.m_pos_x;
	//m_pos_y = other.m_pos_y;
	// 	tile_table& m_table はそのまま
}

void tetrimino::register_table() {
	for (int x = 0; x < 4; ++x) {
		for (int y = 0; y < 4; ++y) {
			bool exist;
			exist = tiles_kind[static_cast<int>(m_type)][static_cast<int>(m_dir)][y][x];
			if (exist) {
				m_table(m_pos_x + x, m_pos_y + y).set_status(m_color);
			}
		}
	}
}

void tetrimino::unregister_table() {
	for (int x = 0; x < 4; ++x) {
		for (int y = 0; y < 4; ++y) {
			bool exist;
			exist = tiles_kind[static_cast<int>(m_type)][static_cast<int>(m_dir)][y][x];
			if (exist) {
				m_table(m_pos_x + x, m_pos_y + y).set_status(tile::tile_status::NONE);
			}
		}
	}
}

bool tetrimino::check_possible_change_pos_dir(int pos_x, int pos_y, direction dir) {
	unregister_table(); // 今の自分のタイルはノーカン
	for (int x = 0; x < 4; ++x) {
		for (int y = 0; y < 4; ++y) {
			bool exist;
			exist = tiles_kind[static_cast<int>(m_type)][static_cast<int>(dir)][y][x];
			if (exist) {

				// テーブルからはみ出していたら不可能
				bool x_out, y_out;
				x_out = pos_x + x < 0 || pos_x + x >= static_cast<int>(m_table.x_size());
				y_out = pos_y + y < 0 || pos_y + y >= static_cast<int>(m_table.y_size());
				if (x_out || y_out) {
					//_RPT0(_CRT_WARN, "out of table\n");
					register_table(); // 元に戻す。
					return false;
				}

				// 移動しようとする場所の tile がすでに NONE でなかった場合不可能
				if (m_table(pos_x + x, pos_y + y).get_status() != tile::tile_status::NONE) {
					register_table(); // 元に戻す。
					return false;
				}
			}
		}
	}
	register_table(); // 元に戻す。
	return true;
}

void tetrimino::decide_color_from_type() {
	switch (m_type) {
	case mino_type::I:
		m_color = tile::tile_status::LIGHT_BLUE;
		break;
	case mino_type::O:
		m_color = tile::tile_status::YELLOW;
		break;
	case mino_type::T:
		m_color = tile::tile_status::PURPLE;
		break;
	case mino_type::L:
		m_color = tile::tile_status::ORANGE;
		break;
	case mino_type::J:
		m_color = tile::tile_status::BLUE;
		break;
	case mino_type::S:
		m_color = tile::tile_status::GREEN;
		break;
	case mino_type::Z:
		m_color = tile::tile_status::RED;
		break;
	default:
		m_color = tile::tile_status::NONE;
		break;
	}
}

bool tetrimino::change_pos_dir(int pos_x, int pos_y, direction dir) {
	++m_total_operate_num;
	if (dir != m_dir) {
		++m_total_roll_count;
		_RPTN(_CRT_WARN, "m_total_roll_count : %d\n", m_total_roll_count);
	}

	if (!check_possible_change_pos_dir(pos_x, pos_y, dir)) {// 移動できない
		if (pos_x == m_pos_x && pos_y == m_pos_y && dir != m_dir) {	// 回転の場合
			// ずらして入ればおっけー
			if (check_possible_change_pos_dir(pos_x, pos_y + 1, dir)) {
				pos_x = pos_x;
				pos_y = pos_y + 1;
				goto OK;
			}
			if (check_possible_change_pos_dir(pos_x, pos_y - 1, dir)) {
				pos_x = pos_x;
				pos_y = pos_y - 1;
				goto OK;
			}
			if (check_possible_change_pos_dir(pos_x + 1, pos_y, dir)) {
				pos_x = pos_x + 1;
				pos_y = pos_y;
				goto OK;
			}
			if (check_possible_change_pos_dir(pos_x - 1, pos_y, dir)) {
				pos_x = pos_x - 1;
				pos_y = pos_y;
				goto OK;
			}
			if (check_possible_change_pos_dir(pos_x + 1, pos_y + 1, dir)) {
				pos_x = pos_x + 1;
				pos_y = pos_y + 1;
				goto OK;
			}
			if (check_possible_change_pos_dir(pos_x - 1, pos_y + 1, dir)) {
				pos_x = pos_x - 1;
				pos_y = pos_y + 1;
				goto OK;
			}
			if (check_possible_change_pos_dir(pos_x + 1, pos_y - 1, dir)) {
				pos_x = pos_x + 1;
				pos_y = pos_y - 1;
				goto OK;
			}
			if (check_possible_change_pos_dir(pos_x - 1, pos_y - 1, dir)) {
				pos_x = pos_x - 1;
				pos_y = pos_y - 1;
				goto OK;
			}
			if (m_type == mino_type::I) {
				switch (m_dir) {
					case direction::UP:
						if (check_possible_change_pos_dir(pos_x, pos_y - 2, dir)) {
							pos_x = pos_x;
							pos_y = pos_y - 2;
							goto OK;
						}
						break;
					case direction::RIGHT:
						if (check_possible_change_pos_dir(pos_x - 2, pos_y, dir)) {
							pos_x = pos_x - 2;
							pos_y = pos_y;
							goto OK;
						}
						break;
					case direction::DOWN:
						if (check_possible_change_pos_dir(pos_x, pos_y + 2, dir)) {
							pos_x = pos_x;
							pos_y = pos_y + 2;
							goto OK;
						}
						break;
					case direction::LEFT:
						if (check_possible_change_pos_dir(pos_x + 2, pos_y, dir)) {
							pos_x = pos_x + 2;
							pos_y = pos_y;
							goto OK;
						}
						break;
				}
			}
		}
		// 不可能
		return false;
	}
OK: // おっけー
	unregister_table();
	m_pos_x = pos_x;
	m_pos_y = pos_y;
	m_dir = dir;
	register_table();
	return true;
}

bool tetrimino::drop(int drop_cycle) {
	bool land = false;
	const int FORGIVE_TOTAL_ROLL_COUNT = 10;
	const int LAND_COUNT = 30;
	++m_drop_count;

	if (!check_possible_change_pos_dir(m_pos_x, m_pos_y + 1, m_dir)) { //地面と接しているとき
		if (m_dir != m_last_dir && m_land_forgiven_roll_count > 0) { // 回転したとき
			--m_land_forgiven_roll_count;
			if (m_land_forgiven_drop_count < LAND_FORGIVEN_DROP_COUNT) {
				++m_land_forgiven_drop_count;
			}
		}

		if (m_drop_count >= LAND_COUNT) { // 着地するやも
			m_drop_count = 0;
			--m_land_forgiven_drop_count;
			if (m_land_forgiven_drop_count == 0) { // 着地
				land = true;
			}
		}
		if (m_total_roll_count > FORGIVE_TOTAL_ROLL_COUNT) { // 回転しすぎたときは強制着地
			land = true;
		}
		//_RPTN(_CRT_WARN, "forgiven_drop_count: %d, forgiven_roll_count: %d, total_roll_count: %d\n", m_land_forgiven_drop_count, m_land_forgiven_roll_count, m_total_roll_count);

		static int last_pos_x, last_pos_y;
		static direction last_dir;
		static u_int unmove_count = 0;
		if (last_pos_x == m_pos_x && last_pos_y == m_pos_y && last_dir == m_dir) {
			++unmove_count;
		}
		else {
			unmove_count = 0;
		}
		last_pos_x = m_pos_x;
		last_pos_y = m_pos_y;
		last_dir = m_dir;
		if (unmove_count >= 30) { // 前回の状態から変わってないときは早めに着地
			land = true;
			_RPT0(_CRT_WARN, "unmove_land\n");
		}
	}
	else {
		if (m_drop_count >= drop_cycle) {
			m_drop_count = 0;
			change_pos_dir(m_pos_x, m_pos_y + 1, m_dir);
			m_land_forgiven_drop_count = LAND_FORGIVEN_DROP_COUNT;
			m_land_forgiven_roll_count = LAND_FORGIVEN_ROLL_COUNT;
		}
	}

	m_last_dir = m_dir;

	return land;
}

bool tetrimino::start_drop(u_int pos_x, u_int pos_y) {
	bool gameover = false;
	for (int x = 0; x < 4; ++x) {
		for (int y = 0; y < 4; ++y) {
			bool exist;
			exist = tiles_kind[static_cast<int>(m_type)][static_cast<int>(m_dir)][y][x];

			// ミノが落下し始める位置の tile がすでに NONE でなかった場合さらに1段上を確かめる
			while (exist && m_table(pos_x + x, pos_y + y).get_status() != tile::tile_status::NONE) {
				pos_y = pos_y - 1;
			}
			// 10×20からはみ出していたらゲームオーバー
			bool y_out;
			y_out = pos_y + y < 3;
			if (y_out) {
				//_RPT0(_CRT_WARN, "y_out\n");
				gameover = true;
			}
		}
	}
	m_pos_x = pos_x;
	m_pos_y = pos_y;
	register_table();

	m_total_operate_num = 0;
	m_total_roll_count = 0;
	m_land_forgiven_drop_count = LAND_FORGIVEN_DROP_COUNT;
	m_land_forgiven_roll_count = LAND_FORGIVEN_ROLL_COUNT;
	return gameover;
}

const int tetrimino::get_pos_x() {
	return m_pos_x;
}

const int tetrimino::get_pos_y() {
	return m_pos_y;
}

const tetrimino::direction tetrimino::get_dir() {
	return m_dir;
}

const tetrimino::mino_type tetrimino::get_type() {
	return m_type;
}

void tetrimino::make_new_random_mino() {
	m_type = static_cast<mino_type>(random_int(0, static_cast<int>(mino_type::NUM) - 1));
	m_dir = direction::UP;

	decide_color_from_type();
}
