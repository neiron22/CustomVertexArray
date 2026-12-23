#include<SFML/Graphics/RenderWindow.hpp>
#include<SFML/Graphics/Shader.hpp>
#include<SFML/Window/ContextSettings.hpp>
#include<SFML/Window/Event.hpp>
#include<iostream>
#include<numbers>
#include"resource.h"

#include"ShaderLoader.hpp"

#include"Rand.hpp"

#include"CustomVA.hpp"

int main() {

	/*sf::ContextSettings settings;
	settings.majorVersion = 3;
	settings.minorVersion = 3;*/
	sf::RenderWindow window(sf::VideoMode::getDesktopMode(), "SFML", sf::Style::Default );
	window.setVerticalSyncEnabled(true);
	window.setFramerateLimit(60);

	sf::Vector2f WindSize = static_cast<sf::Vector2f>(window.getSize());

	setlocale(LC_ALL , "RU");
	
	glewExperimental = GL_TRUE;
	if (glewInit() != GLEW_OK) {
		std::cerr << "Ошибка инициализации GLEW!" << std::endl;
		return -1;
	}

	sf::Shader shader;
	std::string vertCode = ShaderLoader::LoadShaderFromResource(IDR_VERTEX_SHADER);

	// Загружаем только вершинный (как ты и хотел)
	shader.loadFromMemory(vertCode, sf::Shader::Vertex);

	VertexArray vertarr;
	float P2 = float(std::numbers::pi) * 2.f;

	vertarr.append({ { 0.f,0.f } , sf::Color::White });

	int N = 4;
	float Rad = 160.f;

	for (int i = 0; i < N; i++) {
		float angle = (static_cast<float>(i) / N) * P2;
		if (i >= 2) {
		vertarr.indices.push_back(0);
		vertarr.indices.push_back(vertarr.vertices.size() - 1);}

		sf::Vector2f pos(sinf(angle)*Rad , cosf(angle)*Rad);

		vertarr.append(Vertex{ pos ,sf::Color::Green});}
	vertarr.indices.push_back(0);
	vertarr.indices.push_back(vertarr.vertices.size() - 1);
	vertarr.indices.push_back(1);

	vertarr.setPosition(WindSize * 0.5f);

	vertarr.upload();

	sf::View view;
	
	while (window.isOpen()) {

		sf::Event event;

		while (window.pollEvent(event)) {
			if (event.type == sf::Event::Closed ||
				sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
				window.close();
			}
			if (event.type == event.Resized) {
				sf::Vector2f newSize = sf::Vector2f(window.getSize());
				view.setSize(newSize);
				view.setCenter(newSize * 0.5f);
				window.setView(view);
			}
		}

		window.clear();
			
		window.draw(vertarr ,&shader);
		vertarr.upload();

		window.display();
}return 0;}