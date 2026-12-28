#pragma once

#include "demo.hpp"
#include <string>

class PhongLighting : public Demo {
public:
    bool init() override;
    void run() override;
    void cleanup() override;
    void handle_input() override;

    ~PhongLighting();
private:

    static constexpr uint32_t WINDOW_WIDTH { 800 };
    static constexpr uint32_t WINDOW_HEIGHT { 800 };

    static constexpr std::string_view VERT_SHADER_DIR { "src/demos/phong_lighting/phong.vert" };
    static constexpr std::string_view FRAG_SHADER_DIR { "src/demos/phong_lighting/phong.frag" };
    
    SDL_Window* window_ { nullptr };
    SDL_GLContext context_ = { nullptr };
    bool sdl_initialized_ { false };
    bool running_ { true };
};