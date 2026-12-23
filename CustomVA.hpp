#pragma once
#include <GL/glew.h>
#include <SFML/OpenGL.hpp>
#include<SFML/Graphics/Transform.hpp>
#include<SFML/Graphics/RenderTarget.hpp>
#include<SFML/Graphics/Drawable.hpp>
#include <vector>
#include <cstdint>   // uint16_t
#include <cstddef>   // offsetof
#include "Vertex.hpp"

class VertexArray : public sf::Drawable {
    void rebuild() const;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    sf::Vector2f m_pos = { 0.f, 0.f };
    float m_rot = 0.f;
    sf::Vector2f m_scale = { 1.f, 1.f };
    mutable sf::Transform m_transform;
    mutable bool m_dirty = true;

    GLuint m_vbo = 0;
    GLuint m_ebo = 0;
    bool m_uploaded = false;
public:

    std::vector<Vertex> vertices;
    std::vector<uint16_t> indices;
    // 1. 
    VertexArray();
    ~VertexArray();
    VertexArray(const VertexArray&) = delete;
    VertexArray& operator=(const VertexArray&) = delete;

    // 2. изменения
    VertexArray& setPosition(sf::Vector2f p);
    VertexArray& setRotation(float deg);
    VertexArray& setScale(sf::Vector2f s);

    VertexArray& Move(sf::Vector2f s);
    VertexArray& Rotate(float deg);
    VertexArray& Scale(sf::Vector2f s);


    sf::Vector2f getPosition() const;
    float getRotation() const;
    sf::Vector2f getScale() const;
    const sf::Transform& getTransform() const;

    // 3. Данные 
    void append(const Vertex& v, bool addIndices = true);
    void appendVertex(const Vertex& v);
    void addIndexedVertex(const Vertex& v);
    void addIndex(uint16_t index);
    void AddReusabVert(std::initializer_list<uint16_t> list);
    void AddReusabVert(size_t index, std::initializer_list<uint16_t> list);
    void upload();
    void updateIndices();
};