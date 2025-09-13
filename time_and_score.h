#pragma once

#include "object_display.h"

class time_and_score : public object_display
{
public:
	//	time	ゲームスタートからの経過時間を表す変数への参照
	time_and_score(const int& time);
	virtual void display();
	// m_scoreのリセット
	void reset();
	// スコアの加算
	//	add_value	追加するスコアの値
	void add_score(int add_value);

private:
	const int& m_time;
	int m_score;
};