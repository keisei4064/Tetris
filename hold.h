#pragma once

#include "object_display.h"
#include "tile.h"
#include "tetrimino.h"
#include "tile_table.h"

class hold : public object_display
{
private:
	const static int WIDTH = 4;
	const static int HEIGHT = 4;
	const static int TILE_SIZE = 20;

	tile_table m_table;
	tetrimino m_mino;
	bool m_have;

public:
	hold();
	virtual void display();

	// ホールド中のミノを返す
	tetrimino get_hold_mino();
	// ミノをホールドする
	void set_hold_mino(tetrimino mino);
	// ミノホールドしているか
	bool if_have();

	// ホールドしているミノの削除
	void reset();
};