//constants.hpp
#pragma once
#include<numbers>

namespace constants {
	constexpr float P = static_cast<float>(std::numbers::pi);
	constexpr float P2 = P * 2.f;
	constexpr float toRadian = P / 180.f;
}