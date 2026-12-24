//ParamShape.hpp
#pragma once
#include<SFML/System/Vector2.hpp>
#include<SFML/Graphics/Color.hpp>
struct ParamShape{
	sf::Vector2f pos;
	unsigned int poligon;
	float radius ,angle;
	sf::Color color;

	ParamShape(sf::Vector2f pos, sf::Color color, unsigned int poligon, float radius, float angle);
};

