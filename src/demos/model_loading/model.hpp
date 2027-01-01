#pragma once

#include <assimp/scene.h>
#include <assimp/texture.h>

#include <vector>

#include "vertex.hpp"
#include "texture.hpp"

using Vertices = std::vector<Vertex>;
using Indices = std::vector<uint32_t>;

class Model {
public:
    Model(const std::string& dir) { load_model(dir); }

    void draw();

private:
    std::string dir_;
    bool load_model(const std::string& dir);
    bool init_from_scene(const aiScene* scene, const std::string& dir);
    void init_mesh(uint32_t index, const aiMesh* mesh);
    bool init_materials(const aiScene* scene, const std::string& dir);
    void destroy();

    struct ModelInstance {
        ModelInstance() = default;
        ~ModelInstance() { destroy(); }

        void destroy();
        void init(const Vertices& vertices, const Indices& indices);
            
        uint32_t vbo;
        uint32_t ebo;
        uint32_t vao;
        uint32_t num_indices;
        uint32_t material_index;

        Vertices vertices;
        Indices indices;
    };

    std::vector<ModelInstance> instances_;
    std::vector<Texture> textures_;
};
