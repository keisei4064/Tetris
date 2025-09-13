#include "status.h"

status::status() :
	m_mode(gamemode::STANDBY)
{
	reset();
}

void status::update() {
	if (m_mode == gamemode::START || m_mode == gamemode::FALLING 
		|| m_mode == gamemode::LAND || m_mode == gamemode::SERVE) {
		++m_time;
	}
	m_drop_cycle = 25 - (m_mino_count / 3);
	if (m_drop_cycle < 2) {
		m_drop_cycle = 2;
	}
}

void status::reset() {
	m_score = 0;
	m_time = 0;
	m_drop_cycle = 60;
	m_mino_count = 0;
}

void status::mino_count() {
	++m_mino_count;
}

int status::get_mino_count() {
	return m_mino_count;
}

status::gamemode status::get_mode() {
	return m_mode;
}

void status::set_mode(gamemode mode) {
	m_mode = mode;
}

const int& status::get_time() {
	return m_time;
}

const int status::get_drop_cycle() {
	return m_drop_cycle;
}
