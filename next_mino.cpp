#include "next_mino.h"
#include "tetrimino.h"

next_mino::next_mino() :
    object_display(495, 100),
    m_table(WIDTH, HEIGHT, TILE_SIZE, m_point.x, m_point.y),
    m_mino1(m_table),
    m_mino2(m_table),
    m_mino3(m_table)
{
    m_mino3.change_pos_dir(0, 8, tetrimino::direction::UP);
    m_mino2.change_pos_dir(0, 4, tetrimino::direction::UP);
    m_mino1.change_pos_dir(0, 0, tetrimino::direction::UP);

    m_table.clear();
    m_mino1.register_table();
    m_mino2.register_table();
    m_mino3.register_table();
}

void next_mino::display() {
    m_table.display();
    DrawBox(m_point.x - 10, m_point.y, m_point.x + (4 * TILE_SIZE) + 10, m_point.y + (12 * TILE_SIZE), GetColor(255, 255, 255), FALSE);
    DrawBox(m_point.x + 5, m_point.y - 10, m_point.x + 75, m_point.y + 10, GetColor(0, 0, 0), TRUE);
    DrawString(m_point.x + 20, m_point.y - 10, "NEXT", GetColor(50, 50, 255));
    //DrawBox(m_point.x, m_point.y, m_point.x + 4, m_point.y + 4, GetColor(0, 0, 255), TRUE);
}

tetrimino next_mino::mino_proceed() {
    m_table.clear();

    tetrimino serve_mino(m_mino1);
    m_mino1 = m_mino2;
    m_mino2 = m_mino3;
    do {
        m_mino3.make_new_random_mino();
    } while (m_mino3.get_type() == m_mino2.get_type() && m_mino3.get_type() == m_mino2.get_type());

    m_mino1.register_table();
    m_mino2.register_table();
    m_mino3.register_table();

    return serve_mino;
}

void next_mino::reset() {
    for (int i = 0; i < 3; ++i) {
        mino_proceed();
    }
}
