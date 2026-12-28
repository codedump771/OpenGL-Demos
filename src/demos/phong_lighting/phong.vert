#version 460 core
layout (location = 0) in vec3 a_pos;
layout (location = 1) in vec3 a_norm;
layout (location = 2) in vec2 a_uv;

uniform mat4 model;
uniform mat4 projection;
uniform mat4 view;

out vec3 eye_position;
out vec3 eye_normal;

void main() {
    eye_position = vec3(view * model * vec4(a_pos, 1.0f));
    eye_normal = normalize(vec3(view * model * vec4(a_norm, 0.0f)));
    gl_Position = projection * view * model * vec4(a_pos, 1.0f);
}