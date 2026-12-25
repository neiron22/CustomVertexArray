//ShaderBuilder.cpp
#include "ShaderBuilder.hpp"


std::string cm::rotate(float speed, float dir) {
    return cm::rotate(std::to_string(speed) , std::to_string(dir));
}

std::string cm::rotate(std::string uniformSeed, std::string uniformDir)
{return cm::Chunk({
        "float ang = u_time * " + uniformSeed + " * " + uniformDir + ";",
        "float c = cos(ang), s = sin(ang);",
        "pos = vec2(pos.x*c - pos.y*s, pos.x*s + pos.y*c);"
        });}

std::string cm::deviation(float amount) {
    return cm::Chunk({ "float ph = atan(pos.y, pos.x) * 2.0;",
    "pos += normalize(pos + vec2(0.001)) * sin(u_time*2.0 + ph) * " + std::to_string(amount) + ";"
        });
}

std::string cm::move(float x, float y){
return Text({"pos += vec2("+std::to_string(x) + "," + std::to_string(y) +");"});
}

std::string cm::Chunk(const std::initializer_list<std::string>& text)
{return "{\n" + Text(text) + "}\n";}

std::string cm::Text(const std::initializer_list<std::string>& text)
{
    std::string rez;
    for (const auto& i : text) {
        rez += i; rez += '\n';
    }
    return rez;
}
