#pragma once

#include <string>

#include "demo.hpp"

class ModelLoading : public Demo {
public:
    bool init() override;
    void run() override;
    ~ModelLoading();

private:
    static constexpr uint32_t WINDOW_WIDTH{800};
    static constexpr uint32_t WINDOW_HEIGHT{800};

    static constexpr std::string_view VERT_SHADER_DIR{"src/demos/phong_lighting/phong.vert"};
    static constexpr std::string_view FRAG_SHADER_DIR{"src/demos/phong_lighting/phong.frag"};
    static constexpr std::string_view MODEL_DIR{"media/Suzzane.obj"};

    void cleanup() override;
    void handle_input() override;

    SDL_Window* window_{nullptr};
    SDL_GLContext context_ = {nullptr};
    bool sdl_initialized_{false};
    bool running_{true};
};