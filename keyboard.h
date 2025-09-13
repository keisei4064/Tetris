#pragma once
#include "DxLib.h"

class keyboard
{
private:
	int m_key_condition[256];

public:
	void update();

	// 指定したキーが押されていれば真
	const bool check_key_push(const int key_code);

	// 押されているキーナンバーを返す。何も押されていないときは-1を返す。
	// \戻り値 押されているキーナンバー
	const int get_key_push_number();
	
	// 長押しされているキーナンバーを返す。何も長押しされていないとき、または他に長押しではなく押されたキーがあるときは-1を返す。
	//	int& count	押されている長さを返す
	// \戻り値 押されているキーナンバー
	const int get_key_long_push_number(int& count);
};