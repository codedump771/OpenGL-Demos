#define STB_IMAGE_IMPLEMENTATION

#include "texture.hpp"

#include <stb_image/stb_image.h>

#include <print>
#include <string>

Texture::Texture(Texture&& other) noexcept : id_(other.id_) {
    other.id_ = 0;
}

Texture& Texture::operator=(Texture&& other) noexcept {
    if (this != &other) {
        destroy();
        id_ = other.id_;
        other.id_ = 0;
    }
    return *this;
}

Texture::~Texture() {
    destroy();
}

bool Texture::load(std::string_view path, bool flip_vertically) {
    stbi_set_flip_vertically_on_load(flip_vertically);

    int width;
    int height;
    uint8_t* pixels = stbi_load(std::string(path).c_str(), &width, &height, nullptr, 4);
    if (!pixels) {
        std::println("[ERROR] Failed to load texture '{}': {}", path, stbi_failure_reason());
        return false;
    }

    GLuint new_id;
    glCreateTextures(GL_TEXTURE_2D, 1, &new_id);
    glTextureParameteri(new_id, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTextureParameteri(new_id, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTextureParameteri(new_id, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTextureParameteri(new_id, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTextureStorage2D(new_id, 1, GL_RGBA8, width, height);
    glTextureSubImage2D(new_id, 0, 0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    stbi_image_free(pixels);

    destroy();
    id_ = new_id;
    return true;
}

void Texture::bind(uint32_t unit) const {
    glBindTextureUnit(unit, id_);
}

void Texture::destroy() {
    if (id_) {
        glDeleteTextures(1, &id_);
        id_ = 0;
    }
}
