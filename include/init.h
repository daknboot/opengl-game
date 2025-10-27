#ifndef INIT_H
#define INIT_H

#include <GLFW/glfw3.h>

typedef void (*resizeFunc)(int width, int height, void *user);

typedef struct {
	GLFWwindow 	*window;
	int width, height;
}
Gfx;

int 	gfx_init 		(Gfx *g, int width, int height, const char *title);
void  	gfx_set_resize 	(Gfx *g, resizeFunc func, void *user);
void  	gfx_begin_frame	(Gfx *g);
void  	gfx_end_frame	(Gfx *g);
void  	gfx_shutdown	(Gfx *g);

#endif
