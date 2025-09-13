#include "sound.h"
#include "DxLib.h"

int sound::m_technotoris;
int sound::m_start;
int sound::m_gameover;
int sound::m_land;
int sound::m_hold;
int sound::m_erace;
int sound::m_invalid;
int sound::m_operate_shift;
int sound::m_operate_turn;

void sound::load_sound_file() {
	if (m_technotoris != 0) return;
	m_technotoris = LoadSoundMem("sound/technotoris.wav");
	m_start = LoadSoundMem("sound/スタート.wav");
	m_gameover = LoadSoundMem("sound/ゲームオーバー.wav");
	m_land = LoadSoundMem("sound/着地2.wav");
	m_hold = LoadSoundMem("sound/ホールド1.wav");
	m_erace = LoadSoundMem("sound/消えた.wav");
	m_invalid = LoadSoundMem("sound/無効.wav");
	m_operate_shift = LoadSoundMem("sound/カッ1.wav");
	m_operate_turn = LoadSoundMem("sound/カッ2.wav");
}

void sound::play_technotoris() {
	if (!CheckSoundMem(m_start) && !CheckSoundMem(m_technotoris)) {
		PlaySoundMem(m_technotoris, DX_PLAYTYPE_LOOP);
	}
}

void sound::play_start() {
	PlaySoundMem(m_start, DX_PLAYTYPE_BACK);
}

void sound::play_gameover() {
	StopSoundMem(m_technotoris);
	PlaySoundMem(m_gameover, DX_PLAYTYPE_BACK);
}

void sound::play_land() {
	PlaySoundMem(m_land, DX_PLAYTYPE_BACK);
}

void sound::play_hold() {
	PlaySoundMem(m_hold, DX_PLAYTYPE_BACK);
}

void sound::play_erace() {
	PlaySoundMem(m_erace, DX_PLAYTYPE_BACK);
}

void sound::play_invalid() {
	PlaySoundMem(m_invalid, DX_PLAYTYPE_BACK);
}

void sound::play_operate_shift() {
	PlaySoundMem(m_operate_shift, DX_PLAYTYPE_BACK);
}

void sound::play_operate_turn() {
	PlaySoundMem(m_operate_turn, DX_PLAYTYPE_BACK);
}
