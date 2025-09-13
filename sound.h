#pragma once

class sound
{
private:
	static int m_technotoris;
	static int m_start;
	static int m_gameover;
	static int m_land;
	static int m_hold;
	static int m_erace;
	static int m_invalid;
	static int m_operate_shift;
	static int m_operate_turn;

public:
	static void load_sound_file();
	static void play_technotoris();
	static void play_start();
	static void play_gameover();
	static void play_land();
	static void play_hold();
	static void play_erace();
	static void play_invalid();
	static void play_operate_shift();
	static void play_operate_turn();
};