#include "tile.h"

int tile::m_tile_image[9];

tile::tile() : m_status(tile_status::NONE) {
}

tile::tile(tile_status status_value) : m_status(status_value) {
}

void tile::operator=(const tile& other) {
	m_status = other.m_status;
}

const tile::tile_status tile::get_status() {
	return m_status;
}

void tile::set_status(tile::tile_status status) {
	m_status = status;
}

const int tile::get_tile_image_handle() {
	return m_tile_image[static_cast<int>(m_status)];
}

bool tile::exist() {
	return m_status != tile_status::NONE;
}

void tile::load_tile_image() {
	if (m_tile_image[0] == 0) {
		LoadDivGraph("images/tiles.png", 9, 9, 1, 17, 17, m_tile_image);
	}
}
