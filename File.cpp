#include<SFML/Graphics/RenderWindow.hpp>
#include<SFML/Graphics/Shader.hpp>
#include<SFML/Window/Event.hpp>
#include<SFML/System/Clock.hpp>
#include<iostream>
#include<numbers>
#include"resource.h"
#include"ShaderLoader.hpp"
#include"CustomVA.hpp"

int main() {
    sf::RenderWindow window(sf::VideoMode::getDesktopMode(), "SFML");
    window.setVerticalSyncEnabled(true);

    glewExperimental = GL_TRUE;
    glewInit();

    sf::Shader shader;
    std::string vertCode = ShaderLoader::LoadShaderFromResource(IDR_VERTEX_SHADER);
    if (!shader.loadFromMemory(vertCode, sf::Shader::Vertex)) {
        std::cerr << "Ошибка шейдера" << std::endl;
        return -1;
    }

    VertexArray vertarr;
    float P2 = float(std::numbers::pi) * 2.f;
    int N = 4;
    float Rad = 160.f;

    vertarr.append({ { 0.f,0.f }, sf::Color::White });
    for (int i = 0; i < N; i++) {
        float angle = (float(i) / N) * P2;
        if (i >= 2) {
            vertarr.indices.push_back(0);
            vertarr.indices.push_back(vertarr.vertices.size() - 1);
        }
        sf::Vector2f pos(sinf(angle) * Rad, cosf(angle) * Rad);
        sf::Color col = (i == 0) ? sf::Color::Red : sf::Color::Green;
        vertarr.append(Vertex{ pos, col });
    }
    vertarr.indices.push_back(0);
    vertarr.indices.push_back(vertarr.vertices.size() - 1);
    vertarr.indices.push_back(1);

    vertarr.setPosition(sf::Vector2f(window.getSize()) * 0.5f);
    vertarr.upload();

    sf::Clock clock;
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed || sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
                window.close();
        }

        float rotation = clock.getElapsedTime().asSeconds() * 3.0f;
        shader.setUniform("u_rotation", rotation);

        window.clear();
        window.draw(vertarr, &shader);
        window.display();
    }
    return 0;
}