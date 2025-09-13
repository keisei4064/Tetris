#include <random>

int random_int(int min, int max) {
	static std::random_device rnd;
	static std::mt19937 mt(rnd());

	std::uniform_int_distribution<int> range_random(min, max);
	return range_random(mt);
}