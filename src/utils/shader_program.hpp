#pragma once

#include <glad/gl.h>

#include <glm/glm.hpp>
#include <string>
#include <vector>

struct ShaderProps {
    GLenum kind;
    std::string dir;
};

class ShaderProgram {
private:
    std::vector<uint32_t> shaders_;
    uint32_t program_id_;

    void initialize(const std::vector<ShaderProps>& shaders);
    void link();

public:
    ShaderProgram(const std::vector<ShaderProps>& shaders) { initialize(shaders); }
    ShaderProgram(std::string_view vs, std::string_view fs) {
        initialize({{GL_VERTEX_SHADER, std::string(vs)}, {GL_FRAGMENT_SHADER, std::string(fs)}});
    }

    ShaderProgram(const ShaderProgram& other) = delete;
    ShaderProgram& operator=(const ShaderProgram& other) = delete;

    ~ShaderProgram() { glDeleteProgram(program_id_); }

    void use() const;

    void set_mat4(const std::string& name, const glm::mat4& mat) const {
        glUniformMatrix4fv(glGetUniformLocation(program_id_, name.c_str()), 1, GL_FALSE,
                           &mat[0][0]);
    }

    void set_int(const std::string& name, int value) const {
        glUniform1i(glGetUniformLocation(program_id_, name.c_str()), value);
    }
};
