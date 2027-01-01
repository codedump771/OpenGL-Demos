#pragma once

#include <glad/gl.h>

#include <cstdint>
#include <string_view>

class Texture {
public:
    Texture() = default;

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    Texture(Texture&& other) noexcept;
    Texture& operator=(Texture&& other) noexcept;
    ~Texture();

    bool load(std::string_view path, bool flip_vertically = true);
    void bind(uint32_t unit) const;
    void destroy();

private:
    GLuint id_{};
};
