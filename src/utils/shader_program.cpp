#include "shader_program.hpp"

#include <fstream>
#include <print>

void ShaderProgram::initialize(const std::vector<ShaderProps>& shaders) {
    program_id_ = glCreateProgram();

    for (auto& props : shaders) {
        uint32_t shader = glCreateShader(props.kind);

        std::ifstream file(props.dir, std::ios::binary);
        file.exceptions(std::ifstream::failbit | std::istream::badbit);

        file.seekg(0, std::ios::end);
        auto size = file.tellg();
        file.seekg(0, std::ios::beg);

        std::string source(size, '\0');
        file.read(source.data(), size);

        const char* c_source = source.c_str();
        glShaderSource(shader, 1, &c_source, nullptr);
        glCompileShader(shader);

        int success;

        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            int log_length;
            glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &log_length);
            std::string infolog(log_length, '\0');
            glGetShaderInfoLog(shader, log_length, nullptr, infolog.data());

            std::println("[ERROR] {}", infolog);
        }

        glAttachShader(program_id_, shader);
        shaders_.push_back(shader);
    }

    link();
}

void ShaderProgram::link() {
    int success;
    glLinkProgram(program_id_);
    glGetProgramiv(program_id_, GL_LINK_STATUS, &success);
    if (!success) {
        int log_length;
        glGetProgramiv(program_id_, GL_INFO_LOG_LENGTH, &log_length);
        std::string infolog(log_length, '\0');
        glGetProgramInfoLog(program_id_, log_length, nullptr, infolog.data());

        std::println("[ERROR] {}", infolog);
    }

    for (uint32_t shader : shaders_) {
        glDeleteShader(shader);
    }
}

void ShaderProgram::use() const { glUseProgram(program_id_); }