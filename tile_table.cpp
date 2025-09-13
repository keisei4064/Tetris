#include "tile_table.h"
#include "tile.h"
#include <vector>

tile_table::tile_table(int x_size, int y_size, int tile_size, int m_point_x, int m_point_y) :
	object_display(m_point_x, m_point_y),
	m_table(x_size, std::vector<tile>(y_size)),
	m_tile_size(tile_size){}

void tile_table::display() {
	// タイルの描写
	for (u_int x = 0; x < m_table.size(); ++x) { // y
		for (u_int y = 0; y < m_table[0].size(); ++y) { // x
			DrawExtendGraph(m_point.x + (m_tile_size * x), m_point.y + (m_tile_size * y),
				m_point.x + (m_tile_size * (x + 1)), m_point.y + (m_tile_size * (y + 1)),
				m_table[x][y].get_tile_image_handle(), TRUE);
		}
	}
}

tile& tile_table::operator()(int x, int y) {

	// テーブルからはみ出していたら不可能
	bool x_out, y_out;
	x_out = x < 0 || x >= static_cast<int>(m_table.size());
	y_out = y < 0 || y >= static_cast<int>(m_table[0].size());

	static int n = 0;
	++n;
	//_RPTN(_CRT_WARN, "[%d][%d] : x_out = %d, y_out = %d : n = %d\n", x, y, x_out, y_out, n);

	if (x_out || y_out) {
		throw "無効な添字が指定されました";
	}
	return m_table[x][y];
}

size_t tile_table::x_size() {
	return m_table.size();
}

size_t tile_table::y_size()
{
	return m_table[0].size();
}

void tile_table::clear() {
	for (u_int x = 0; x < x_size(); x++) {
		for (u_int y = 0; y < y_size(); y++) {
			m_table[x][y].set_status(tile::tile_status::NONE);
		}
	}
}
