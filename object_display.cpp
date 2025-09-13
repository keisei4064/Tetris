#include "object_display.h"

object_display::object_display(int x, int y) :
	m_point{ x, y }
{
}

const int object_display::get_x() {
	return m_point.x;
}

const int object_display::get_y() {
	return m_point.y;
}

void object_display::get_xy(int& x, int& y) {
	x = m_point.x;
	y = m_point.y;
}

void object_display::set_x(int x) {
	m_point.x = x;
}

void object_display::set_y(int y) {
	m_point.y = y;
}

void object_display::set_xy(int x, int y) {
	m_point.x = x;
	m_point.y = y;
}
