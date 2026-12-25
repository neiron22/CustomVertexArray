#pragma once
#include <string>
#include <utility>

#include"GLSLTypes.hpp"

class ShaderBuilder {
    std::string m_decls;
    std::string m_body;

    void add(const std::string& s) { m_body += s; }

public:
    ShaderBuilder() = default;

    template<typename... Strs>
    ShaderBuilder(Strs&&... strs) {
        (add(std::forward<Strs>(strs)), ...);
    }

    // объявление uniform любого типа, опционально массив
    template<typename T>
    ShaderBuilder& uniform(const std::string& name, int arraySize = 0) {
        std::string line = std::string("uniform ") + glslType<T>() + " " + name;
        if (arraySize > 0) line += "[" + std::to_string(arraySize) + "]";
        line += ";\n";
        if (m_decls.find(line) == std::string::npos)  // дубликат пропускаем
            m_decls += line;
        return *this;
    }

    std::string build() const {
        return "#version 110\n"
            + m_decls +
            "void main() {\n"
            "    vec2 pos = gl_Vertex.xy;\n"
            "    vec4 col = gl_Color;\n"
            + m_body +
            "    gl_Position = gl_ModelViewProjectionMatrix * vec4(pos, 0.0, 1.0);\n"
            "    gl_FrontColor = col;\n"
            "}\n";
    }
};

namespace cm {
    std::string Chunk(const std::initializer_list<std::string>& text);
    std::string Text(const std::initializer_list<std::string>& text);

    std::string rotate(float speed, float dir = 1.f);
    std::string rotate(std::string Seed, std::string Dir = "1.0");

    std::string deviation(float amount);
    std::string deviation(std::string amount);

    std::string move(float x , float y);
    std::string move(std::string vec2);
};