#include <stdio.h>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "init.h"

typedef struct { resizeFunc func; void *user; } resizeCtx;
static resizeCtx s_ctx = {0};

static void framebuffer_cb(GLFWwindow *w, int width, int height)
{
	(void)w;
	glViewport(0, 0, width, height);
}

static void window_cb(GLFWwindow *window, int w, int h)
{
	(void)window;
	if (s_ctx.func) s_ctx.func(w, h, s_ctx.user);
}

int gfx_init(Gfx *g, int width, int height, const char *title)
{
	if (!g) return 0;

	if (!glfwInit())
	{
		fprintf(stderr, "Failed to initialize GLFW\n");
		return 0;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	#ifdef __APPLE__
		glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	#endif

	g -> window = glfwCreateWindow(width, height, title, NULL, NULL);
	if (!g -> window)
	{
		fprintf(stderr, "Failed to create window\n");
		glfwTerminate();
		return 0;
	}

	g -> width 	= width;
	g -> height = height;

	glfwMakeContextCurrent(g -> window);
	glfwSetWindowUserPointer(g -> window, g);

	int ver = gladLoadGL(glfwGetProcAddress);
	if (!ver)
	{
		fprintf(stderr, "Failed to load GLAD\n");
		return 0;
	}

	glViewport(0, 0, width, height);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_CULL_FACE);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glfwSetFramebufferSizeCallback(g -> window, framebuffer_cb);
	glfwSetWindowSizeCallback(g -> window, window_cb);

	printf("Loaded OpenGL %d.%d\n", GLAD_VERSION_MAJOR(ver), GLAD_VERSION_MINOR(ver));
	return 1;
}

void  	gfx_set_resize 	(Gfx *g, resizeFunc func, void *user)
{
	s_ctx.func = func;
	s_ctx.user = user;

	if (g && g -> window && func)
	{
		int w, h;
		glfwGetWindowSize(g -> window, &w, &h);
		func(w, h, user);
	}
}

void  	gfx_begin_frame	(Gfx *g)
{
	(void)g;
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);
}

void  	gfx_end_frame	(Gfx *g)
{
	glfwSwapBuffers(g -> window);
	glfwPollEvents();
}

void  	gfx_shutdown	(Gfx *g)
{
	if (!g) return;
	if (g -> window) glfwDestroyWindow(g -> window);
	glfwTerminate();
}
