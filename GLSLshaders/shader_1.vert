#version 110

uniform float u_rotation;

void main() {
    float c = cos(u_rotation);
    float s = sin(u_rotation);

    vec2 p = vec2(
            gl_Vertex.x * c - gl_Vertex.y * s,
            gl_Vertex.x * s + gl_Vertex.y * c
    );

    gl_Position = gl_ModelViewProjectionMatrix * vec4(p, 0.0, 1.0);
    gl_FrontColor = gl_Color;
}