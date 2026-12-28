#define STB_IMAGE_IMPLEMENTATION

#include "camera_demo.hpp"
#include "mesh.hpp"
#include "shader_program.hpp"
#include <glad/gl.h>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <print>
#include <stb_image/stb_image.h>
#include <string_view>

CameraDemo::~CameraDemo() {
    cleanup();
}

bool CameraDemo::init() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::println("[ERROR] SDL_Init failed: {}", SDL_GetError());
        return false;
    }
    sdl_initialized_ = true;

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    window_ = SDL_CreateWindow("Camera Demo", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_OPENGL);
    if (!window_) {
        std::println("[ERROR] SDL_CreateWindow failed: {}", SDL_GetError());
        return false;
    }
    if (!SDL_SetWindowRelativeMouseMode(window_, true)) {
        std::println("[ERROR] SDL_SetWindowRelativeMouseMode failed: {}", SDL_GetError());
        return false;
    }

    context_ = SDL_GL_CreateContext(window_);
    if (!context_) {
        std::println("[ERROR] SDL_GL_CreateContext failed: {}", SDL_GetError());
        return false;
    }

    if (!gladLoadGL(reinterpret_cast<GLADloadfunc>(SDL_GL_GetProcAddress))) {
        std::println("[ERROR] Failed to load OpenGL functions");
        return false;
    }

    SDL_GL_SetSwapInterval(1);
    glEnable(GL_DEPTH_TEST);
    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
    past_ = static_cast<float>(SDL_GetTicks()) / 1000.0f;

    int w, h;
    stbi_set_flip_vertically_on_load(true);
    uint8_t* data = stbi_load("media/crate.png", &w, &h, nullptr, 4);

    if (!data) {
        std::println("[ERROR] stbi error: {}", stbi_failure_reason());
        return false;
    }

    glCreateTextures(GL_TEXTURE_2D, 1, &texture_);

    glTextureParameteri(texture_, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTextureParameteri(texture_, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTextureParameteri(texture_, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTextureParameteri(texture_, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTextureStorage2D(texture_, 1, GL_RGBA8, w, h);
    glTextureSubImage2D(texture_, 0, 0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, data);
    stbi_image_free(data);

    return true;
}

void CameraDemo::run() {
    Mesh cube = Mesh::cube();
    ShaderProgram shader("src/demos/camera_demo/camera.vert", "src/demos/camera_demo/camera.frag");
    shader.use();

    const glm::mat4 projection = glm::perspective(
        glm::radians(45.0f),
        1.0f,
        0.1f,
        100.0f);
    shader.set_mat4("projection", projection);

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, 0.0f, -1.0f));
    shader.set_mat4("model", model);

    while (running_) {
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glBindTextureUnit(0, texture_);

        shader.use();
        cube.bind();

        glm::quat q_yaw = glm::angleAxis(glm::radians(yaw_), glm::vec3(0.0f, 1.0f, 0.0f));
        glm::quat q_pitch = glm::angleAxis(glm::radians(pitch_), glm::vec3(1.0f, 0.0f, 0.0f));

        orientation_ = glm::normalize(q_yaw * q_pitch);

        glm::mat4 view = glm::mat4_cast(glm::conjugate(orientation_)) * glm::translate(glm::mat4(1.0f), -camera_pos_);

        shader.set_mat4("view", view);

        cube.draw();

        handle_input();

        SDL_GL_SwapWindow(window_);
    }
}

void CameraDemo::cleanup() {
    if (texture_) {
        glDeleteTextures(1, &texture_);
        texture_ = 0;
    }
    if (context_) {
        SDL_GL_DestroyContext(context_);
        context_ = nullptr;
    }
    if (window_) {
        SDL_DestroyWindow(window_);
        window_ = nullptr;
    }
    if (sdl_initialized_) {
        SDL_Quit();
        sdl_initialized_ = false;
    }
}

void CameraDemo::handle_mouse_motion(const SDL_Event& event) {
    constexpr float sensitivity = 0.1f;
    yaw_ += -event.motion.xrel * sensitivity;
    pitch_ += -event.motion.yrel * sensitivity;
    pitch_ = glm::clamp(pitch_, -89.0f, 89.0f);
}

void CameraDemo::handle_input() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            running_ = false;
            return;
        }
        if (event.type == SDL_EVENT_MOUSE_MOTION) {
            handle_mouse_motion(event);
        }
    }

    const float current = static_cast<float>(SDL_GetTicks()) / 1000.0f;
    delta_time_ = current - past_;
    past_ = current;

    const float camera_speed = camera_speed_ * delta_time_;
    const bool* keymap = SDL_GetKeyboardState(nullptr);
    camera_front_ = orientation_ * glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 camera_right = orientation_ * glm::vec3(1.0f, 0.0f, 0.0f);

    if (keymap[SDL_SCANCODE_W]) {
        camera_pos_ += camera_front_ * camera_speed;
    }
    if (keymap[SDL_SCANCODE_S]) {
        camera_pos_ -= camera_front_ * camera_speed;
    }
    if (keymap[SDL_SCANCODE_D]) {
        camera_pos_ += camera_right * camera_speed;
    }
    if (keymap[SDL_SCANCODE_A]) {
        camera_pos_ -= camera_right * camera_speed;
    }
    if (keymap[SDL_SCANCODE_SPACE]) {
        camera_pos_ += camera_up_ * camera_speed;
    }
    if (keymap[SDL_SCANCODE_LSHIFT]) {
        camera_pos_ -= camera_up_ * camera_speed;
    }
}

glm::mat4 CameraDemo::look_at(const glm::vec3& pos, const glm::vec3& direction, const glm::vec3& up) {
    const glm::vec3 forward = glm::normalize(direction - pos);
    const glm::vec3 camera_x = glm::cross(forward, up);
    const glm::vec3 camera_y = glm::cross(camera_x, forward);
    const glm::vec3 camera_z = -forward;

    return glm::mat4(
        camera_x.x, camera_y.x, camera_z.x, 0.0f,
        camera_x.y, camera_y.y, camera_z.y, 0.0f,
        camera_x.z, camera_y.z, camera_z.z, 0.0f,
        -glm::dot(pos, camera_x), -glm::dot(pos, camera_y), -glm::dot(pos, camera_z), 1.0f);
}

int main() {
    CameraDemo demo;

    if (!demo.init()) {
        return 1;
    }

    demo.run();
    return 0;
}
