#pragma once
#include<SFML/System/Vector2.hpp>
#include<SFML/Graphics/Color.hpp>
struct Vertex{
	sf::Vector2f pos;
	sf::Color color;

	Vertex(sf::Vector2f pos = { 0.f,0.f }, sf::Color color = sf::Color::White):
		pos(pos),color(color){}

	~Vertex() noexcept = default;
};

