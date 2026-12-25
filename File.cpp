#include<SFML/Graphics/RenderWindow.hpp>
#include<SFML/Graphics/Shader.hpp>
#include<SFML/Window/Event.hpp>
#include<SFML/System/Clock.hpp>
#include<iostream>
#include<numbers>

#include"resource.h"
#include"ShaderLoader.hpp"
#include"ShaderBuilder.hpp"

#include"VertexArray.hpp"
#include"AddShapeInVertArr.hpp"
#include"Rand.hpp"
#include"constants.hpp"

int main() {
    //sf::ContextSettings settings;
   //settings.majorVersion = 3;
    //settings.minorVersion = 3;
    //settings.attributeFlags = sf::ContextSettings::Core;
    sf::RenderWindow window(sf::VideoMode::getDesktopMode(), "SFML" , sf::Style::Default/*, settings*/);
    window.setVerticalSyncEnabled(true);
    window.setFramerateLimit(60);

    sf::Vector2f WindSize = static_cast<sf::Vector2f>(window.getSize());

    glewExperimental = GL_TRUE;
    glewInit();

    ShaderBuilder B(cm::rotate("randomAngle" , "1.0"));
    B.uniform<glsl::Float>("u_time").
    uniform<glsl::Float>("randomAngle");
    sf::Shader shader;

    shader.loadFromMemory(B.build() , sf::Shader::Vertex);

   /* std::string vertCode = ShaderLoader::LoadShaderFromResource(IDR_VERTEX_SHADER);
    if (!shader.loadFromMemory(vertCode, sf::Shader::Vertex)) {
        std::cerr << "0sfhibka sheidera" << std::endl;
        return -1;
    }*/

    VertexArray vertarr;

    size_t sfVAcountVertex = 0;

    int N = 8;
    float rad = 100.f;
    for (int i = 0; i < 3; i++) {

       

        for (int i = 0; i < N; i++) {
            float angle = float(i) / N * constants::P2;

            sf::Vector2f pos = sf::Vector2f(cosf(angle), sinf(angle)) * rad;
            //pos += sf::Vector2f(Rand::getf(-15.f , 15.f) , Rand::getf(-15.f, 15.f));

            sf::Color color = { Rand::getU8(0,255),Rand::getU8(0,255), Rand::getU8(0,255),255 };

            unsigned int poligon = Rand::geti(3, 6);

            sfVAcountVertex += size_t(poligon * 3);

            float radius = Rand::getf(8.f, 30.f);

            float anglep = Rand::getf(0.f, 360.f);

            ParamShape param(pos, color, poligon, radius, anglep);

            add::regularPoligon(vertarr, param);
        }

        N *= 2.f;
        rad *= 2.f;

    }
    vertarr.setPosition(sf::Vector2f(window.getSize()) * 0.5f);
    vertarr.upload();

    size_t coutVertex = vertarr.vertices.size();
    size_t coutIndices = vertarr.indices.size();

    std::cout << "vertex - " << coutVertex << '\n';
    std::cout << "index - " << coutIndices << '\n';
    std::cout  << '\n';
    std::cout << "sfVAVertex - " << sfVAcountVertex << '\n' << '\n';

    size_t vaSize = (sizeof(Vertex) * coutVertex) + (sizeof(uint8_t) * coutIndices);
    size_t sfvaSize = (sizeof(sf::Vertex) * sfVAcountVertex);
    std::cout << "memory - " << vaSize << '\n';
    std::cout << "sfVAmemory - " << sfvaSize << '\n';

    std::cout << "optimization - " << (float(sfvaSize - vaSize) / float(sfvaSize))*100.f << '%' << '\n';


    sf::Clock clock;
   

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed || sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
                window.close();
            if (event.type == sf::Event::Resized) {
                sf::View view = window.getDefaultView();
                
                sf::Vector2f NewSize = sf::Vector2f(event.size.width, event.size.height);

                view.setSize(NewSize);
                view.setCenter(NewSize * 0.5f);

                window.setView(view);
            }
        }

        float time = clock.getElapsedTime().asSeconds();
        shader.setUniform("u_time" , time);

        static float angle = 0;
        angle += Rand::getf(-0.02f, 0.02f);

        shader.setUniform("randomAngle" , angle);
        window.clear();
        window.draw(vertarr , &shader);
        window.display();
    }
    return 0;
}