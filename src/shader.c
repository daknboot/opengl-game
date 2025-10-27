#include <glad/gl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "shader.h"

struct Shader {
	GLuint 	program;
	char 	*last_log;
	int 	ok;
};

static void free_and_null(char **p) {
	if (*p) { free(*p); *p = NULL; }
}

static char *dup_cstr(const char *s) {
	if (!s) return NULL;
	size_t n = strlen(s) + 1;
	char *out = (char*)malloc(n);
	if (out) memcpy(out, s, n);
	return out;
}

static void set_log(Shader *s, const char *msg) {
	if (!s) return;
	free_and_null(&s -> last_log);
	s -> last_log = dup_cstr(msg ? msg : "");
}

static char *read_file_all(const char *path) {
	FILE *f = fopen(path, "rb");
	if (!f) return NULL;
	if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return NULL; }
	long len = ftell(f);
	if (len < 0) { fclose(f); return NULL; }
	rewind(f);
	char *buf = (char*)malloc((size_t)len + 1);
	if (!buf) { fclose(f); return NULL; }
	size_t rd = fread(buf, 1, (size_t)len, f);
	fclose(f);
	if (rd != (size_t)len) { free(buf); return NULL; }
	buf[len] = '\0';
	return buf;
}

static int compile_shader(GLenum type, const char *src, GLuint *out, char **log_out) {
	*out = 0;
	if (!src) { *log_out = dup_cstr("Null shader source"); return 0; }

	GLuint sh = glCreateShader(type);
	glShaderSource(sh, 1, (const GLchar* const*)&src, NULL);
	glCompileShader(sh);

	GLint ok = 0;
	glGetShaderiv(sh, GL_COMPILE_STATUS, &ok);

	GLint logLen = 0;
	glGetShaderiv(sh, GL_INFO_LOG_LENGTH, &logLen);

	if (logLen > 1) {
		*log_out = (char*)malloc((size_t)logLen);
		if (*log_out) glGetShaderInfoLog(sh, logLen, NULL, *log_out);
	} else {
		*log_out = dup_cstr("");
	}

	if (!ok) {
		glDeleteShader(sh);
		return 0;
	}

	*out = sh;
	return 1;
}

static int link_program(GLuint vs, GLuint fs, GLuint *out, char **log_out) {
	*out = 0;
	GLuint prog = glCreateProgram();
	glAttachShader(prog, vs);
	glAttachShader(prog, fs);
	glLinkProgram(prog);

	GLint ok = 0;
	glGetProgramiv(prog, GL_LINK_STATUS, &ok);

	GLint logLen = 0;
	glGetProgramiv(prog, GL_INFO_LOG_LENGTH, &logLen);

	if (logLen > 1) {
		*log_out = (char*)malloc((size_t)logLen);
		if (*log_out) glGetProgramInfoLog(prog, logLen, NULL, *log_out);
	} else {
		*log_out = dup_cstr("");
	}

	if (!ok) {
		glDeleteProgram(prog);
		return 0;
	}

	*out = prog;
	return 1;
}

Shader *shader_create_from_sources(const char *vert_src, const char *frag_src) {
	Shader *s = (Shader*)calloc(1, sizeof(*s));
	if (!s) return NULL;

	GLuint vs = 0, fs = 0, prog = 0;
	char *log_v = NULL, *log_f = NULL, *log_p = NULL;

	int ok_v = compile_shader(GL_VERTEX_SHADER, vert_src, &vs, &log_v);
	int ok_f = compile_shader(GL_FRAGMENT_SHADER, frag_src, &fs, &log_f);

	if (!ok_v || !ok_f) {
		size_t lv = log_v ? strlen(log_v) : 0;
		size_t lf = log_f ? strlen(log_f) : 0;
		char *all = (char*)malloc(lv + lf + 64);

		if (all) {
			snprintf(all, lv + lf + 64, "VERTEX LOG:\n%s\nFRAGMENT LOG:\n%s\n", log_v ? log_v : "", log_f ? log_f : "");
			set_log(s, all);
			free(all);
		} else {
			set_log(s, "Failed to compile shader");
		}

		s -> ok = 0;
		if (vs) glDeleteShader(vs);
		if (fs) glDeleteShader(fs);

		free_and_null(&log_v);
		free_and_null(&log_f);
		return s;
	}

	int ok_p = link_program(vs, fs, &prog, &log_p);

	glDeleteShader(vs);
	glDeleteShader(fs);

	if (!ok_p) {
		size_t lp = log_p ? strlen(log_p) : 0;
		char *all = (char*)malloc(lp + 32);
		if (all) {
			snprintf(all, lp + 32, "PROGRAM LINK LOG:\n%s\n", log_p ? log_p : "");
			set_log(s, all);
			free(all);
		} else {
			set_log(s, "Failed to link prgram");
		}

		s -> ok = 0;
		free_and_null(&log_v);
		free_and_null(&log_f);
		free_and_null(&log_p);
		return s;
	}

	s -> program = prog;
	s -> ok = 1;

	//	keep last link log
	set_log(s, log_p ? log_p : "");
	free_and_null(&log_v);
	free_and_null(&log_f);
	free_and_null(&log_p);
	return s;
}

Shader *shader_create_from_files(const char *vertex_path, const char *fragment_path) {
	char *vs = read_file_all(vertex_path);
	char *fs = read_file_all(fragment_path);
	Shader *s = shader_create_from_sources(vs, fs);
	free_and_null(&vs);
	free_and_null(&fs);
	return s;
}

void shader_destroy(Shader *s) {
	if (!s) return;
	if (s -> program) glDeleteProgram(s -> program);
	free_and_null(&s -> last_log);
	free(s);
}

void shader_use(Shader *s) {
	if (!s || !s -> program) return;
	glUseProgram(s -> program);
}

unsigned int shader_get_id(const Shader *s) {
	return s ? s -> program : 0u;
}

static GLint uniform_loc(const Shader *s, const char *name) {
	if (!s || !s -> program || !name) return -1;
	return glGetUniformLocation(s -> program, name);
}

void shader_set_bool(const Shader *s, const char *name, bool value) {
	GLint loc = uniform_loc(s, name);
	if (loc >= 0) glUniform1i(loc, value ? 1 : 0);
}

void shader_set_int(const Shader *s, const char *name, int value) {
	GLint loc = uniform_loc(s, name);
	if (loc >= 0) glUniform1i(loc, value);
}

void shader_set_float(const Shader *s, const char *name, float value) {
	GLint loc = uniform_loc(s, name);
	if (loc >= 0) glUniform1f(loc, value);
}

void shader_set_mat4 (const Shader *s, const char *name, const float *m16)
{
	if (!s || !name || !m16) return;
	GLint loc = glGetUniformLocation(shader_get_id(s), name);
	if (loc >= 0) glUniformMatrix4fv(loc, 1, GL_FALSE, m16);
}

const char *shader_get_log(const Shader *s) {
	return (s && s -> last_log) ? s -> last_log : "";
}

int shader_ok(const Shader *s) {
	return s ? s -> ok : 0;
}
