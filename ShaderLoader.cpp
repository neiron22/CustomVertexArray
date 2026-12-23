//ShaderLoader.cpp
#include "ShaderLoader.hpp"
#include <GL/glew.h>
#include "resource.h"
//---------------//
#include<iostream>
//---------------//

std::string ShaderLoader::LoadShaderFromResource(UINT resourceId) {
    HRSRC hRes = FindResource(nullptr, MAKEINTRESOURCE(resourceId), RT_RCDATA);
    if (!hRes) return "";

    HGLOBAL hData = LoadResource(nullptr, hRes);
    if (!hData) return "";

    const char* data = static_cast<const char*>(LockResource(hData));
    DWORD size = SizeofResource(nullptr, hRes);

    return std::string(data, size);
}

GLuint ShaderLoader::CompileProgram(const std::string& vertSource) {
    GLuint vs = glCreateShader(GL_VERTEX_SHADER);
    const char* c = vertSource.c_str();
    glShaderSource(vs, 1, &c, nullptr);
    glCompileShader(vs);

    GLint ok = GL_FALSE;
    glGetShaderiv(vs, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[2048];
        glGetShaderInfoLog(vs, 2048, nullptr, log);
        std::cerr << "VERT COMPILE:\n" << log << std::endl;
        return 0;
    }

    GLuint prog = glCreateProgram();
    glAttachShader(prog, vs);
    glLinkProgram(prog);

    glGetProgramiv(prog, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[2048];
        glGetProgramInfoLog(prog, 2048, nullptr, log);
        std::cerr << "LINK:\n" << log << std::endl;
        return 0;
    }

    glDeleteShader(vs);
    return prog;
}