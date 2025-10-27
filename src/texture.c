#include <stdio.h>
#include "texture.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

static GLenum infer_src_format(int channels)
{
	switch (channels)
	{
		case 1:  return GL_RED;
		case 2:  return GL_RG;
		case 3:  return GL_RGB;
		case 4:  return GL_RGBA;
		default: return GL_RGB;
	}
}

GLuint tex_load_2d
(
	const char *path,	bool flip_vertical,
	GLint wrap_s,		GLint wrap_t,
	GLint min_filter,	GLint mag_filter
)

{
	int width = 0, height = 0, channels = 0;

	stbi_set_flip_vertically_on_load(flip_vertical);

	unsigned char *data = stbi_load(path, &width, &height, &channels, 0);
	if (!data)
	{
		fprintf(stderr, "Failed to load texture: %s\n", path);
	}

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	GLuint tex = 0;
	glGenTextures(1, &tex);
	glBindTexture(GL_TEXTURE_2D, tex);

	//	wrapping and filtering
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap_s);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap_t);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, min_filter);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, mag_filter);

	GLenum src_format = infer_src_format(channels);

	GLenum internal;
	switch (src_format)
	{
		case GL_RED: 	internal = GL_R8; 	break;
		case GL_RG: 	internal = GL_RG8; 	break;
		case GL_RGB: 	internal = GL_RGB8; break;
		case GL_RGBA: 	internal = GL_RGBA8;break;
		default: 		internal = GL_RGB8; break;
	}

	if (src_format == GL_RED)
	{
		GLint swizzleMask[] = { GL_ONE, GL_ONE, GL_ONE, GL_RED };
		glTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_RGBA, swizzleMask);
	}
	
	glTexImage2D(GL_TEXTURE_2D, 0, internal, width, height,
					0, src_format, GL_UNSIGNED_BYTE, data);

	if (min_filter == GL_NEAREST_MIPMAP_NEAREST ||
        min_filter == GL_LINEAR_MIPMAP_NEAREST  ||
        min_filter == GL_NEAREST_MIPMAP_LINEAR  ||
        min_filter == GL_LINEAR_MIPMAP_LINEAR)
    {
        glGenerateMipmap(GL_TEXTURE_2D);
    }

    stbi_image_free(data);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    return tex;
}

void tex_bind_unit(GLuint texture, GLenum unit)
{
	GLenum glUnit = (unit >= GL_TEXTURE0 && unit <= GL_TEXTURE31) ? unit : (GL_TEXTURE0 + unit);
	glActiveTexture(glUnit);
	glBindTexture(GL_TEXTURE_2D, texture);
}

void tex_set_sampler(GLuint program, const char *uniform_name, GLint unit)
{
	GLint loc = glGetUniformLocation(program, uniform_name);
	if (loc == -1)
	{
		fprintf(stderr, "Uniform \"%s\" not found on program %u\n", uniform_name, program);
		return;
	}

	glUseProgram(program);
	glUniform1i(loc, unit);
}
