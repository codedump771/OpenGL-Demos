#pragma once

#include "demo.hpp"

#include <SDL3/SDL.h>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

class CameraDemo : public Demo {
public:
    ~CameraDemo() override;

    [[nodiscard]] bool init() override;
    void run() override;

private:
    static constexpr int WINDOW_WIDTH { 800 };
    static constexpr int WINDOW_HEIGHT { 800 };
    static constexpr float camera_speed_ { 2.5f }; 

    SDL_Window* window_ { nullptr };
    SDL_GLContext context_ = { nullptr };
    bool sdl_initialized_ { false };
    bool running_ { true };

    glm::vec3 camera_pos_ { 0.0f, 0.0f, 3.0f };
    glm::vec3 camera_front_ { 0.0f, 0.0f, -1.0f };
    glm::vec3 camera_up_ { 0.0f, 1.0f, 0.0f };
    float yaw_ { 0.0f };
    float pitch_ { 0.0f };
    float past_ {};
    float delta_time_ {};

    glm::quat orientation_ { glm::identity<glm::quat>() };
    
    uint32_t texture_ { 0 };

    void cleanup();
    void handle_input();
    void handle_mouse_motion(const SDL_Event& event);
    glm::mat4 look_at(const glm::vec3& pos, const glm::vec3& direction, const glm::vec3& up);
    glm::quat orientation_quat(float yaw, float pitch);
    int get_mipmap_size(int base, int level);
};
