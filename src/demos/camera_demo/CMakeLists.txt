add_executable(camera_demo
    camera_demo.cpp
    ../phong_lighting/mesh.cpp
    texture.cpp
)

target_include_directories(camera_demo PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../phong_lighting
)

target_link_libraries(camera_demo PRIVATE opengl_demos)
