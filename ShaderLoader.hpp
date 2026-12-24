//ShaderLoader.hpp
#pragma once
#include<string>
#include <Windows.h>
#include <GL/glew.h> 
class ShaderLoader{
public:
	static std::string LoadShaderFromResource(UINT resourceId);
	static GLuint CompileProgram(const std::string& vertSource);
};

/*#version 110
uniform float u_rotation;
void main() {
    float c = cos(u_rotation);
    float s = sin(u_rotation);
    vec2 p = vec2(gl_Vertex.x*c - gl_Vertex.y*s, gl_Vertex.x*s + gl_Vertex.y*c);
    gl_Position = gl_ModelViewProjectionMatrix * vec4(p, 0.0, 1.0);
    gl_FrontColor = gl_Color;
}*/

/*#version 330 core

in vec3 sf_Vertex;

uniform vec2 uViewportSize;
uniform vec2 uPixelOffset;

void main()
{
    gl_Position = vec4(sf_Vertex, 1.0);
    vec2 ndcOffset = { 1.f,1.f };
    gl_Position.xy += ndcOffset + gl_Position.w;
}*/