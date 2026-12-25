// GlslTypes.hpp
#pragma once

namespace glsl {
    struct Float {}; struct Vec2 {}; struct Vec3 {}; struct Vec4 {};
    struct Mat3 {};  struct Mat4 {};
}

template<typename T> const char* glslType();
template<> inline const char* glslType<glsl::Float>() { return "float"; }
template<> inline const char* glslType<glsl::Vec2>() { return "vec2"; }
template<> inline const char* glslType<glsl::Vec3>() { return "vec3"; }
template<> inline const char* glslType<glsl::Vec4>() { return "vec4"; }
template<> inline const char* glslType<glsl::Mat3>() { return "mat3"; }
template<> inline const char* glslType<glsl::Mat4>() { return "mat4"; }