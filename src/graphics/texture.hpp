#pragma once
#include <glad/gl.h>
#include <string_view>

class Texture {
    Texture(GLenum target, std::string_view dir);
    void load();
};