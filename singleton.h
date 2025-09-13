#pragma once

template <class T>
class singleton
{
public:
	static T& get_instance() {
		static T instance;
		return instance;
	}

protected:
	singleton() {}
	virtual ~singleton() {}

private:
	void operator=(const singleton& obj) = delete;
	singleton(const singleton& obj) = delete;
};