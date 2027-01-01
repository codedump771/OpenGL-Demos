#include "model.hpp"

#include <assimp/postprocess.h>

#include <assimp/Importer.hpp>
#include <print>

bool Model::load_model(const std::string& dir) {
    destroy();

    Assimp::Importer Importer;

    const aiScene* scene =
        Importer.ReadFile(dir.data(), aiProcess_Triangulate | aiProcess_GenSmoothNormals |
                                          aiProcess_FlipUVs | aiProcess_JoinIdenticalVertices);

    if (!scene) {
        std::println(stderr, "[ERROR] failed parsing: {}", Importer.GetErrorString());
        return false;
    }

    return init_from_scene(scene, dir);
}

void Model::destroy() {
    if (!instances_.empty()) {
        for (uint32_t i = 0; i < instances_.size(); i++) {
            instances_[i].destroy();
        }
    }

    if (!textures_.empty()) {
        for (uint32_t i = 0; i < textures_.size(); i++) {
            textures_[i].destroy();
        }
    }

    return;
}

bool Model::init_from_scene(const aiScene* scene, const std::string& dir) {

    instances_.resize(scene->mNumMeshes);
    textures_.resize(scene->mNumMaterials);
    
    for (uint32_t i = 0; i < instances_.size(); i++) {
        const aiMesh* mesh = scene->mMeshes[i];
        init_mesh(i, mesh);
    }

    return init_materials(scene, dir);
}

void Model::init_mesh(uint32_t index, const aiMesh* mesh) {
    instances_[index].material_index = mesh->mMaterialIndex;

    Vertices vertices;
    Indices indices;

    const aiVector3D zero(0.0f, 0.0f, 0.0f);

    for (uint32_t i = 0; i < mesh->mNumVertices; i++) {
        const aiVector3D* pos = &(mesh->mVertices[i]);
        const aiVector3D* normal = &(mesh->mNormals[i]);
        const aiVector3D* uv = mesh->HasTextureCoords(0) ? &(mesh->mTextureCoords[0][i]) : &zero;

        Vertex vertex{glm::vec3(pos->x, pos->y, pos->z), glm::vec2(uv->x, uv->y),
                      glm::vec3(normal->x, normal->y, normal->z)};

        vertices.push_back(vertex);
    }

    for (uint32_t i = 0; i < mesh->mNumFaces; i++) {
        const aiFace& face = mesh->mFaces[i];

        indices.push_back(face.mIndices[0]);
        indices.push_back(face.mIndices[1]);
        indices.push_back(face.mIndices[2]);
    }

    instances_[index].init(vertices, indices);
}

bool Model::init_materials(const aiScene *scene, const std::string& name) {
    for (uint32_t i = 0; i < scene->mNumMaterials; i++) {
        const aiMaterial* material = scene->mMaterials[i];

        if (material->GetTextureCount(aiTextureType_DIFFUSE) > 0) {
            aiString texture_dir;

            if (material->GetTexture(aiTextureType_DIFFUSE, 0, &texture_dir) == AI_SUCCESS) {
                std::string full_dir = name + "/" + texture_dir.data;
                textures_[i] = Texture();

                if (!textures_[i].load(full_dir)) {
                    return false;
                }
            }
        }
    }

    return true;
}

void Model::draw() {
    for (uint32_t i = 0; i < instances_.size(); i++) {
        glBindVertexArray(instances_[i].vao);

        uint32_t material_index = instances_[i].material_index;
        if (material_index < textures_.size()) {
            textures_[material_index].bind(0);
        }

        glDrawElements(GL_TRIANGLES, instances_[i].indices.size(), GL_UNSIGNED_INT, nullptr);
    }
}

void Model::ModelInstance::init(const Vertices& vertices, const Indices& indices) {

    this->vertices = vertices;
    this->indices = indices;
    
    glCreateVertexArrays(1, &vao);
    glCreateBuffers(1, &vbo);
    glCreateBuffers(1, &ebo);

    glNamedBufferStorage(vbo, vertices.size() * sizeof(Vertex), vertices.data(), 0);
    glNamedBufferStorage(ebo, indices.size() * sizeof(uint32_t), indices.data(), 0);

    glVertexArrayVertexBuffer(vao, 0, vbo, 0, sizeof(Vertex));
    glVertexArrayElementBuffer(vao, ebo);

    glVertexArrayAttribBinding(vao, 0, 0);
    glVertexArrayAttribFormat(vao, 0, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, pos));
    glEnableVertexArrayAttrib(vao, 0);

    glVertexArrayAttribBinding(vao, 1, 0);
    glVertexArrayAttribFormat(vao, 1, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, norm));
    glEnableVertexArrayAttrib(vao, 1);

    glVertexArrayAttribBinding(vao, 2, 0);
    glVertexArrayAttribFormat(vao, 2, 2, GL_FLOAT, GL_FALSE, offsetof(Vertex, uv));
    glEnableVertexArrayAttrib(vao, 2);
}

void Model::ModelInstance::destroy() {
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &ebo);
}
