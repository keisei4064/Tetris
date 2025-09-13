#include "DxLib.h"
#include "time_and_score.h"

time_and_score::time_and_score(const int& time) :
	object_display(55, 30),
	m_time(time),
	m_score(0)
{}

void time_and_score::display() {
	SetFontSize(30);
	DrawFormatString(m_point.x + 10, m_point.y + 10 , GetColor(255, 255, 255), "%6d", m_time / 60);
	DrawFormatString(m_point.x + 10, m_point.y + 60, GetColor(255, 255, 255), "%06d", m_score);
	SetFontSize(13);
	SetFontThickness(5);
	DrawString(m_point.x, m_point.y, "TIME", GetColor(255, 255, 255));
	DrawString(m_point.x, m_point.y + 50, "SCORE", GetColor(255, 255, 255));
	SetFontThickness(8);
	SetFontSize(17);
}

void time_and_score::reset() {
	m_score = 0;
}

void time_and_score::add_score(int add_value) {
	m_score += add_value;
}