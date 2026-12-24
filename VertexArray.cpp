#include "VertexArray.hpp"
#include <SFML/Graphics/Shader.hpp> 
//------------------//
#include<iostream>
//------------------//
// ==================== Жизненный цикл ====================

VertexArray::VertexArray() {
    glGenBuffers(1, &m_vbo);
    glGenBuffers(1, &m_ebo);
}

VertexArray::~VertexArray() {
    if (m_vbo) glDeleteBuffers(1, &m_vbo);
    if (m_ebo) glDeleteBuffers(1, &m_ebo);
}

// ==================== Трансформация ====================

VertexArray& VertexArray::setPosition(sf::Vector2f p) { m_pos = p; m_dirty = true; return *this; }
VertexArray& VertexArray::setRotation(float deg) { m_rot = deg; m_dirty = true;return *this; }
VertexArray& VertexArray::setScale(sf::Vector2f s) { m_scale = s; m_dirty = true;return *this; }

VertexArray& VertexArray::Move(sf::Vector2f p) { m_pos += p; m_dirty = true;return *this; }
VertexArray& VertexArray::Rotate(float deg) { m_rot += deg; m_dirty = true;return *this; }
VertexArray& VertexArray::Scale(sf::Vector2f s) { m_scale += s; m_dirty = true;return *this; }


sf::Vector2f VertexArray::getPosition() const { return m_pos; }
float VertexArray::getRotation() const { return m_rot; }
sf::Vector2f VertexArray::getScale() const { return m_scale; }

const sf::Transform& VertexArray::getTransform() const {
    if (m_dirty) rebuild();
    return m_transform;
}

void VertexArray::rebuild() const {
    m_transform = sf::Transform::Identity;
    m_transform = sf::Transform()
        .translate(m_pos)
        .rotate(m_rot)
        .scale(m_scale);
    m_dirty = false;
}

// ==================== Данные ====================

void VertexArray::append(const Vertex& v, bool addIndices) {
    vertices.push_back(v);
    if (addIndices) {
        indices.push_back(static_cast<uint16_t>(vertices.size() - 1));
    }
    m_uploaded = false;
}

void VertexArray::appendVertex(const Vertex& v) {
    vertices.push_back(v);
    m_uploaded = false;
}

void VertexArray::addIndexVertex(const Vertex& v) {
    vertices.push_back(v);
    indices.push_back(static_cast<uint16_t>(vertices.size() - 1));
    m_uploaded = false;
}

void VertexArray::addIndex(uint16_t index) {
    indices.push_back(index);
    m_uploaded = false;
}

void VertexArray::AddReusabVert(std::initializer_list<uint16_t> list) {
    indices.insert(indices.end(), list);
    m_uploaded = false;
}

void VertexArray::AddReusabVert(size_t index, std::initializer_list<uint16_t> list) {
    indices.insert(indices.begin() + index, list);
    m_uploaded = false;
}

void VertexArray::upload() {
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex),
                                   vertices.data(), GL_STATIC_DRAW);

    updateIndices();
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    m_uploaded = true;
}
void VertexArray::updateIndices() {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(uint16_t), indices.data(), GL_STATIC_DRAW);
}
// ==================== Отрисовка ====================

void VertexArray::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    if (vertices.empty() || indices.empty() || !m_uploaded) return;

    states.transform *= getTransform();
    target.pushGLStates();

    // Привязываем шейдер явно после pushGLStates
    if (states.shader) {
        sf::Shader::bind(states.shader);
    }

    sf::Vector2u size = target.getSize();
    glViewport(0, 0, size.x, size.y);

    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(target.getView().getTransform().getMatrix());
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(states.transform.getMatrix());

    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);

    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_COLOR_ARRAY);
    glVertexPointer(2, GL_FLOAT, sizeof(Vertex), (const void*)offsetof(Vertex, pos));
    glColorPointer(4, GL_UNSIGNED_BYTE, sizeof(Vertex), (const void*)offsetof(Vertex, color));

    glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_SHORT, 0);

    glDisableClientState(GL_COLOR_ARRAY);
    glDisableClientState(GL_VERTEX_ARRAY);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    target.popGLStates();
}