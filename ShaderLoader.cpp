//ShaderLoader.cpp
#include "ShaderLoader.hpp"


#include "resource.h"


std::string ShaderLoader::LoadShaderFromResource(UINT resourceId){
    HRSRC hRes = FindResource(nullptr, MAKEINTRESOURCE(resourceId), RT_RCDATA);
    if (!hRes) return "";
    
    HGLOBAL hData = LoadResource(nullptr, hRes);
    if (!hData) return "";
    
    const char* data = static_cast<const char*>(LockResource(hData));
    DWORD size = SizeofResource(nullptr, hRes);
    
    return std::string(data, size);
}