#include "game_table.h"
#include "tetrimino.h"

game_table::game_table() :
	object_display(220, -40),
	m_table(WIDTH, HEIGHT, TILE_SIZE, m_point.x, m_point.y),
	m_drop_mino(m_table) {}

void game_table::display() {
	// ˜g‚Ì•`ŽÊ
	for (int i = 0; i < WIDTH; ++i) {
		for (int j = 0; j < HEIGHT - 4; ++j) {
			DrawBox(m_point.x + TILE_SIZE * i, m_point.y + 80 + TILE_SIZE * j,
				m_point.x + TILE_SIZE * (i + 1), m_point.y + 80 + TILE_SIZE * (j + 1),
				GetColor(255, 255, 255), FALSE);
		}
	}
	// ƒ^ƒCƒ‹‚Ì•`ŽÊ
	m_table.display();


	DrawFormatString(0, 430, GetColor(255, 255, 255), "mino:x = %d", static_cast<int>(m_drop_mino.get_pos_x()));
	DrawFormatString(0, 445, GetColor(255, 255, 255), "mino:y = %d", static_cast<int>(m_drop_mino.get_pos_y()));
	DrawFormatString(0, 460, GetColor(255, 255, 255), "mino:dir = %d", static_cast<int>(m_drop_mino.get_dir()));
}

void game_table::update(int drop_cycle, bool& land) {
	land = m_drop_mino.drop(drop_cycle) || land;
}

bool game_table::mino_move_down() {
	return m_drop_mino.change_pos_dir(m_drop_mino.get_pos_x(), m_drop_mino.get_pos_y() + 1, m_drop_mino.get_dir());
}

bool game_table::mino_move_right() {
	return m_drop_mino.change_pos_dir(m_drop_mino.get_pos_x() + 1, m_drop_mino.get_pos_y(), m_drop_mino.get_dir());
}

bool game_table::mino_move_left() {
	return m_drop_mino.change_pos_dir(m_drop_mino.get_pos_x() - 1, m_drop_mino.get_pos_y(), m_drop_mino.get_dir());
}

void game_table::mino_move_harddrop() {
	while (!m_drop_mino.drop(1));
}

bool game_table::mino_roll_right() {
	tetrimino::direction dir;
	dir = static_cast<tetrimino::direction>((static_cast<int>(m_drop_mino.get_dir()) + 1) % 4);
	return m_drop_mino.change_pos_dir(m_drop_mino.get_pos_x(), m_drop_mino.get_pos_y(), dir);
}

bool game_table::mino_roll_left() {
	tetrimino::direction dir;
	dir = static_cast<tetrimino::direction>((static_cast<int>(m_drop_mino.get_dir()) + 3) % 4);
	return m_drop_mino.change_pos_dir(m_drop_mino.get_pos_x(), m_drop_mino.get_pos_y(), dir);
}

tetrimino game_table::hold(tetrimino serve_mino, bool if_serve) {
	tetrimino hold_mino = m_drop_mino;
	m_drop_mino.unregister_table();
	m_drop_mino = serve_mino; 
	if (if_serve) {
		m_drop_mino.start_drop(3, 3);
	}
	return hold_mino;
}

int game_table::erace() {
	int erace_line_num = 0;
	for (int y = 0; y < HEIGHT; ++y) {
		int x;
		for (x = 0; x < WIDTH; ++x) {
			if (!m_table(x, y).exist()) {
				break;
			}
		}
		if (x == WIDTH) {// ‚±‚Ì—ñ‚Ìƒ^ƒCƒ‹‚ª‚·‚×‚Ä–„‚Ü‚Á‚Ä‚¢‚é‚È‚ç
			++erace_line_num;
			for (int move_y = y; move_y - 1 >= 0; --move_y) {
				for (int move_x = 0; move_x < WIDTH; ++move_x) {
					m_table(move_x, move_y) = m_table(move_x, move_y - 1);
				}
			}
		}
	}
	return erace_line_num;
}

void game_table::reset() {
	m_table.clear();
}

bool game_table::serve_next_mino(tetrimino next_mino) {
	bool gameover;
	m_drop_mino = next_mino;
	gameover = m_drop_mino.start_drop(3, 3);
	return gameover;
}
