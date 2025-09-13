#pragma once

#include "DxLib.h"

class tile
{
public:
	enum class tile_status { // tile.png と同じ順
		BLUE,
		PURPLE,
		RED,
		GREEN,
		YELLOW,
		LIGHT_BLUE,
		ORANGE,
		GRAY,
		NONE,
	};

private:
	tile_status m_status;
	static int m_tile_image[9];

public:
	tile();
	tile(tile_status status_value);
	void operator=(const tile& other);

public:
	const tile_status get_status();
	void set_status(tile_status status);
	const int get_tile_image_handle();

	// 戻り値	タイルが埋まっているなら真　埋まっていないなら偽
	bool exist();

	// タイルの画像をロード
	static void load_tile_image();
};