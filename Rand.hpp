//Rand.hpp
#pragma once
#include<random>
class Rand {
	static std::random_device rd;
	static std::mt19937 gen;
public:
	static int geti(int min, int max);
	static uint8_t getU8(uint8_t min, uint8_t max);
	static float getf(float min, float max);
};