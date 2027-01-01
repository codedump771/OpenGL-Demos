cmake_minimum_required(VERSION 3.21)

project(opengl_demos LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_BUILD_TYPE Release)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

foreach(config DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${config} "${CMAKE_BINARY_DIR}")
endforeach()

include(FetchContent)

FetchContent_Declare(SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.2.26
    GIT_SHALLOW TRUE
)

set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SDL_SHARED ON CACHE BOOL "" FORCE)
set(SDL_STATIC OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(SDL3)

FetchContent_Declare(glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git    
    GIT_TAG 1.0.3
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(glm)

find_package(OpenGL REQUIRED)

set(INCLUDE_DIRS
    src/utils
    extern
)

set(GLAD_SOURCE_DIR extern/glad/src)
set(GLAD_INCLUDE_DIR extern/glad/include)
add_library(glad STATIC ${GLAD_SOURCE_DIR}/gl.c)
target_include_directories(glad PUBLIC ${GLAD_INCLUDE_DIR})

set(SOURCES
    src/utils/shader_program.cpp
)

add_library(${PROJECT_NAME} STATIC ${SOURCES})

target_include_directories(${PROJECT_NAME} PUBLIC ${INCLUDE_DIRS})

target_link_libraries(${PROJECT_NAME} PUBLIC 
    SDL3::SDL3
    glm::glm 
    OpenGL::GL 
    glad 
)

add_subdirectory(src/demos/camera_demo)
add_subdirectory(src/demos/phong_lighting)
add_subdirectory(src/demos/model_loading)