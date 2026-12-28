#version 460 core
layout (location = 0) in vec3 a_pos;
layout (location = 1) in vec3 a_norm;
layout (location = 2) in vec2 a_uv;

out vec2 tex_coord;

uniform mat4 model;
uniform mat4 projection;
uniform mat4 view;

void main() {
    tex_coord = a_uv;
    gl_Position = projection * view * model * vec4(a_pos, 1.0);
}