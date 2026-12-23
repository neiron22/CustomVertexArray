#include<SFML/Graphics/RenderWindow.hpp>
#include<SFML/Window/Event.hpp>
#include<iostream>
#include<numbers>
#include"CustomVA.hpp"

int main() {
	sf::RenderWindow window(sf::VideoMode::getDesktopMode() , "SFML");
	window.setVerticalSyncEnabled(true);
	window.setFramerateLimit(60);

	sf::Vector2f WindSize = static_cast<sf::Vector2f>(window.getSize());


	glewExperimental = GL_TRUE;
	if (glewInit() != GLEW_OK) {
		std::cerr << "Ошибка инициализации GLEW!" << std::endl;
		return -1;
	}

	VertexArray vertarr;
	float P2 = float(std::numbers::pi) * 2.f;

	vertarr.append({});

	int N = 20;
	float Rad = 60.f;

	for (int i = 0; i < N; i++) {
		float angle = (static_cast<float>(i) / N) * P2;

		if (i >= 2) {
			vertarr.indices.push_back(0);
			vertarr.indices.push_back(vertarr.vertices.size() - 1);
		}

		sf::Vector2f pos(sinf(angle)*Rad , cosf(angle)*Rad);
		if ((i + 1) % 5 == 0) { pos *= 2.f; }
		vertarr.append(Vertex{ pos ,{255,0,0,0} });

		if (i == N - 1) {
			vertarr.indices.push_back(0);
			vertarr.indices.push_back(vertarr.vertices.size() - 1);
			vertarr.indices.push_back(1);
		}
	}
	vertarr.setPosition({ 400.f,400.f });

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

		window.draw(vertarr);
		
		window.display();
}return 0;}