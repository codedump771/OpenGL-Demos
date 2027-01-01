add_executable(phong_lighting
    phong_lighting.cpp
    mesh.cpp
)

target_link_libraries(phong_lighting PRIVATE opengl_demos)
