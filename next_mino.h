#pragma once

#include "object_display.h"
#include "tetrimino.h"
#include "tile_table.h"

class next_mino : public object_display
{
private:
	const static int WIDTH = 4;
	const static int HEIGHT = 4 * 3;
	const static int TILE_SIZE = 20;

	tile_table m_table;
	tetrimino m_mino1, m_mino2, m_mino3;

public:
	next_mino();
	virtual void display();

	// ミノを進める
	//  戻り値	game_tableに渡すミノ
	tetrimino mino_proceed();

	// 待機中のミノのリセット
	void reset();
};