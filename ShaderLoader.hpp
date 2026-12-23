//ShaderLoader.hpp
#pragma once
#include<string>
#include <Windows.h>

class ShaderLoader{

public:
	static std::string LoadShaderFromResource(UINT resourceId);
};

