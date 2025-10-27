#ifndef TEXTURE_H
#define TEXTURE_H
#include <stdbool.h>
#include <glad/gl.h>

GLuint tex_load_2d(
	const char *path,
	bool flip_vertical,
	GLint wrap_s, 		GLint wrap_t,
	GLint min_filter, 	GLint mag_filter);

void tex_bind_unit(GLuint texture, GLenum unit);

void tex_set_sampler(GLuint program, const char *uniform_name, GLint unit);

#endif
