#include "hold.h"

hold::hold() :
    object_display(70, 150),
    m_table(WIDTH, HEIGHT, TILE_SIZE, m_point.x, m_point.y),
    m_mino(m_table),
    m_have(false)
{
    m_mino.register_table();
}

void hold::display() {
    DrawBox(m_point.x - 10, m_point.y, m_point.x + (4 * TILE_SIZE) + 10, m_point.y + (4 * TILE_SIZE), GetColor(255, 255, 255), FALSE);
    DrawBox(m_point.x + 5, m_point.y - 10, m_point.x + 75, m_point.y + 10, GetColor(0, 0, 0), TRUE);
    DrawString(m_point.x + 20, m_point.y - 10, "HOLD", GetColor(255, 255, 30));
    if (m_have) {
        m_table.display();
    }
}

tetrimino hold::get_hold_mino() {
    return m_mino;
}

void hold::set_hold_mino(tetrimino mino) {
    m_have = true;
    m_mino.unregister_table();
    m_mino = mino;
    m_mino.change_pos_dir(0, 0, tetrimino::direction::UP);
    m_mino.register_table();
}

bool hold::if_have() {
    return m_have;
}

void hold::reset() {
	m_have = false;
}
