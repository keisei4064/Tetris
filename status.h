#pragma once

class status
{
public:
	enum class gamemode {
		STANDBY,
		START,
		SERVE,
		FALLING,
		LAND,
		GAMEOVER,
		PAUSE,
	};

private:
	int m_score;
	int m_time;
	int m_clock;
	int m_drop_cycle;
	int m_mino_count;
	gamemode m_mode;

public:
	status();
	void update();
	void reset();
	void mino_count();
	int get_mino_count();
	void stop();
	const int get_score();
	const int& get_time();
	const int get_clock();
	const int get_drop_cycle();
	const gamemode get_gamemode();
	void set_score(int score);
	void set_time(int time);
	void set_clock(int clock);
	void set_drop_cycle(int drop_speed);
	gamemode get_mode();
	void set_mode(gamemode mode);
};