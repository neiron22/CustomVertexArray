//Model.hpp
#pragma once
#include<SFML/Graphics/Shader.hpp>
#include"VertexArray.hpp"
#include"Range.hpp"
struct Model{
	VertexArray VertArr;
	std::vector<Range> Diapozons;
	sf::Shader shader;
};

