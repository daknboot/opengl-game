#include "mesh.h"

int mesh_create(Mesh *m, const float *vertices, size_t vertCount,
                         const unsigned *indices, size_t indexCount)
{
    const GLsizei stride = 8 * sizeof(float);

    if (!m || !vertices || !indices) return 0;

    glGenVertexArrays   (1, &m -> vao);
    glGenBuffers        (1, &m -> vbo);
    glGenBuffers        (1, &m -> ebo);

    glBindVertexArray(m -> vao);

    glBindBuffer(GL_ARRAY_BUFFER, m -> vbo);
    glBufferData(GL_ARRAY_BUFFER, vertCount * sizeof(float), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m -> ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexCount * sizeof(unsigned), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);

    m -> indexCount = (GLsizei)indexCount;
    return 1;
}

void mesh_bind(const Mesh *m)
{
    glBindVertexArray(m ? m -> vao : 0);
}

void mesh_draw(const Mesh *m)
{
    if (m) glDrawElements(GL_TRIANGLES, m -> indexCount, GL_UNSIGNED_INT, 0);
}

void mesh_destroy(Mesh *m)
{
    if (!m) return;
    if (m -> ebo) glDeleteBuffers(1, &m -> ebo);
    if (m -> vbo) glDeleteBuffers(1, &m -> vbo);
    if (m -> vao) glDeleteVertexArrays(1, &m -> vao);
    *m = (Mesh) {0};
}
