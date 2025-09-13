#pragma once

#include "tile.h"
#include "object_display.h"
#include <vector>

class tile_table : public object_display
{
private:
	std::vector<std::vector<tile> > m_table;
	int m_tile_size;

public:
	tile_table(int x_size, int y_size, int tile_size, int m_point_x, int m_point_y);
	virtual void display();
	tile& operator()(int x, int y);
	size_t x_size();
	size_t y_size();
	// ‘S‚Ä‚Ìƒ^ƒCƒ‹‚ðNONE‚É‚·‚é
	void clear();
};