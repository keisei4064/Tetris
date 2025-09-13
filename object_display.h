#pragma once

class object_display
{
public:
	struct coordinate
	{
		int x;
		int y;
	};

protected:
	coordinate m_point;

public:
	object_display(int x, int y);

public:
	// このオブジェクトの表示
	virtual void display() = 0;
	// x座標を返す
	const int get_x();
	// y座標を返す
	const int get_y();
	// x座標をy座標を返す
	void get_xy(int& x, int& y);
	// x座標を変更する
	void set_x(int x);
	// y座標を変更する
	void set_y(int y);
	// x座標とy座標を変更する
	void set_xy(int x, int y);
};