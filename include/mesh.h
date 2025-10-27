#ifndef MESH_H
#define MESH_H

#include <stddef.h>
#include <glad/gl.h>

typedef struct Mesh
{
	GLuint 		vao, vbo, ebo;
	GLsizei 	indexCount;
} Mesh;

int mesh_create(Mesh *m, const float *vertices, size_t vertCount,
						 const unsigned *indices, size_t indexCount);

void mesh_bind 		(const Mesh *m);
void mesh_draw  	(const Mesh *m);
void mesh_destroy 	(Mesh *m);

#endif
