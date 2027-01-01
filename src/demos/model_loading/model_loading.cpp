#include "model_loading.hpp"

#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <glad/gl.h>

#include <assimp/Importer.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <print>

#include "model.hpp"
#include "shader_program.hpp"

bool ModelLoading::init() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::println("[ERROR] SDL_Init failed: {}", SDL_GetError());
        return false;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    window_ = SDL_CreateWindow("Model Loading", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_OPENGL);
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

    return true;
}

void ModelLoading::run() {

    Model suzanne = Model("media/Suzanne.obj");
    
    ShaderProgram shader(VERT_SHADER_DIR, FRAG_SHADER_DIR);
    shader.use();

    const glm::mat4 projection = glm::perspective(glm::radians(45.0f), 1.0f, 0.1f, 100.0f);
    shader.set_mat4("projection", projection);

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, 0.0f, -1.0f));
    shader.set_mat4("model", model);

    glm::mat4 view = glm::mat4(1.0f);
    view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));
    shader.set_mat4("view", view);

    while (running_) {
        handle_input();

        glClearColor(0.2f, 0.6f, 0.8f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        float time = static_cast<float>(SDL_GetTicks()) / 1000.0f;

        model = glm::rotate(model, 0.01f, glm::vec3(0.0f, 1.0f, 0.0f));
        shader.set_mat4("model", model);
        
        shader.use();
        suzanne.draw();
        
        SDL_GL_SwapWindow(window_);
    }
}

void ModelLoading::cleanup() {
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

ModelLoading::~ModelLoading() { cleanup(); }

void ModelLoading::handle_input() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            running_ = false;
            return;
        }
    }
}

int main() {
    ModelLoading demo;

    if (!demo.init()) {
        return 1;
    }

    demo.run();
    return 0;
}
