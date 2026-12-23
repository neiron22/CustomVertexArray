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

