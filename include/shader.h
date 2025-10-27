#ifndef SHADER_H
#define SHADER_H

#include <stddef.h>   /* size_t */
#include <stdbool.h>  /* bool   */
#include <stdint.h>   /* uint32_t */

/* Forward declare an opaque handle. Definition lives in the .c implementation. */
typedef struct Shader Shader;

/* ---- Creation / Destruction ------------------------------------------------ */

/* Create a shader program from two files (paths to GLSL source). Returns NULL on failure. */
Shader* shader_create_from_files(const char* vertex_path, const char* fragment_path);

/* Alternative: create from in-memory source strings (each must be a valid null-terminated GLSL string). */
Shader* shader_create_from_sources(const char* vertex_src, const char* fragment_src);

/* Destroy and free all resources (also deletes the GL program). */
void shader_destroy(Shader* s);

/* ---- Use / Introspection --------------------------------------------------- */

/* glUseProgram(program). Safe to call with NULL (no-op). */
void shader_use(Shader* s);

/* Return the underlying GL program ID (0 if s == NULL). */
unsigned int shader_get_id(const Shader *s);

/* ---- Uniform helpers (by name) -------------------------------------------- */

/* All setters are no-ops if s == NULL or name == NULL. */
void shader_set_bool (const Shader *s, const char *name, bool   value);
void shader_set_int  (const Shader *s, const char *name, int    value);
void shader_set_float(const Shader *s, const char *name, float  value);
void shader_set_mat4 (const Shader *s, const char *name, const float *m16);

/* ---- Error / Logging ------------------------------------------------------- */

/* Returns the most recent compile/link log associated with S (or an empty string).
   The returned pointer is owned by the Shader; it remains valid until the next
   call that may update the log (e.g., creation, relink, or another get_log).
   Returns "" if s == NULL. */
const char* shader_get_log(const Shader *s);

/* Convenience: returns 1 if last operation succeeded (compile+link), 0 otherwise. */
int shader_ok(const Shader *s);

#endif
