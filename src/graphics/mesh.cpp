#include "mesh.hpp"
#include "glad/gl.h"

void Mesh::initialize() {
    glCreateVertexArrays(1, &vao_);
    glCreateBuffers(1, &vbo_);

    glNamedBufferStorage(vbo_, count() * sizeof(Vertex), data(), 0);
    glVertexArrayVertexBuffer(vao_, 0, vbo_, 0, sizeof(Vertex));

    if (!indices_.empty()) {
        glCreateBuffers(1, &ebo_);
        glNamedBufferStorage(ebo_, indices_.size() * sizeof(uint32_t), indices_.data(), 0);
        glVertexArrayElementBuffer(vao_, ebo_);
    }

    glVertexArrayAttribBinding(vao_, 0, 0);
    glVertexArrayAttribFormat(vao_, 0, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, pos));
    glEnableVertexArrayAttrib(vao_, 0);

    glVertexArrayAttribBinding(vao_, 1, 0);
    glVertexArrayAttribFormat(vao_, 1, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, norm));
    glEnableVertexArrayAttrib(vao_, 1);
}

void Mesh::bind() {
    glBindVertexArray(vao_);
}

void Mesh::draw() {
    if (!indices_.empty()) {
        glDrawElements(GL_TRIANGLES, indices_.size(), GL_UNSIGNED_INT, nullptr);
    } else {
        glDrawArrays(GL_TRIANGLES, 0, count());   
    }
}
