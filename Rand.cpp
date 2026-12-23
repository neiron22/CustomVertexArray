//Rand.cpp
#include"Rand.hpp"

std::random_device Rand::rd;
std::mt19937 Rand::gen(rd());

uint8_t Rand::getU8(uint8_t min, uint8_t max)
{

	std::uniform_int_distribution<int> dis(min, max);
	return dis(gen);
}

float Rand::getf(float min, float max)
{
	std::uniform_real_distribution<float> dis(min , max);
	return dis(gen);
}
