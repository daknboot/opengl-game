#include <stdbool.h>
#include <stdio.h>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <cglm/cglm.h>

#include "camera2d.h"
#include "fps.h"
#include "init.h"
#include "input.h"
#include "mesh.h"
#include "shader.h"
#include "text.h"
#include "texture.h"
#include "transform.h"

static Transform g_transform;
static Camera2D  g_cam;

static void on_resize(int w, int h, void *user)
{
	Gfx *gfx = (Gfx*)user;
	if (gfx)
	{
		gfx -> width  = w;
		gfx -> height = h;
	}
	cam2d_resize(&g_cam, w, h);
}

int main(void)
{
//								initialization
	Gfx gl = {0};
	if (!gfx_init(&gl, 800, 1200, "OpenGL")) return 1;
	gfx_set_resize(&gl, on_resize, &gl);
	glfwSwapInterval(0); //		1=vsync,	0=uncapped

	Shader *shader = shader_create_from_files("shaders/quad.vs", "shaders/quad.fs");
	if (!shader_ok(shader))
	{
		fprintf(stderr, "Failed to load shader\n%s\n", shader_get_log(shader));
		shader_destroy(shader);
		gfx_shutdown(&gl);
		return 1;
	}

	//		texture stuffs
	GLuint texture1 = tex_load_2d
	(
		"textures/updog.png",	true,
		GL_CLAMP_TO_EDGE,		GL_CLAMP_TO_EDGE,
		GL_LINEAR,				GL_LINEAR
	);

	GLuint texture2 = tex_load_2d
	(
		"textures/holo.png", 	true,
		GL_CLAMP_TO_EDGE,		GL_CLAMP_TO_EDGE,
		GL_LINEAR,				GL_LINEAR
	);

	if (!texture1 || !texture2)
	{
		fprintf(stderr, "Failed to load one or more textures\n");
	}

	float vertices[] =
	{
		//	positions				//	colors					//	texture
		 1.0f,	 1.0f,	0.0f,		1.0f,	0.0f,	0.0f,		1.0f,	1.0f,
		 1.0f,	-1.0f,	0.0f,		0.0f,	1.0f,	0.0f,		1.0f,	0.0f,
		-1.0f, 	-1.0f,	0.0f,		0.0f,	0.0f,	1.0f,		0.0f,	0.0f,
		-1.0f,	 1.0f,	0.0f,		1.0f,	1.0f,	0.0f,		0.0f,	1.0f
	};

	unsigned index[] = {	0,1,3 ,	1,2,3	};

	Mesh quad = {0};
	mesh_create(&quad, vertices, sizeof(vertices)/sizeof(float), index, sizeof(index)/sizeof(unsigned));

	t_init 		(&g_transform);
	t_translate (&g_transform, (vec3) { gl.width/2.0f, gl.height/2.0f, 0.0f });
	t_scale 	(&g_transform, (vec3) { 150.0f, 150.0f, 1.0f });
	t_rebuild 	(&g_transform);

	cam2d_init(&g_cam, gl.width, gl.height, -1.0f, 1.0f);

	if (!text_init()) fprintf(stderr, "Failed to initialize text\n");

	double prev = glfwGetTime();

	Fps fps;
	fps_init(&fps);

	while (!glfwWindowShouldClose(gl.window))
	{
		double now = glfwGetTime();
		float dt = (float)(now - prev);
		prev = now;

		handle_input(gl.window, &g_transform, dt);
		t_clamp(&g_transform, (float)gl.width, (float)gl.height);

		gfx_begin_frame(&gl);

		shader_use(shader);
		shader_set_mat4(shader, "proj",  (const float*)g_cam.proj);
		shader_set_mat4(shader, "model", (const float*)g_transform.model);

		tex_bind_unit(texture1, GL_TEXTURE0);
		tex_set_sampler(shader_get_id(shader), "texture1", 0);

		tex_bind_unit(texture2, GL_TEXTURE1);
		tex_set_sampler(shader_get_id(shader), "texture2", 1);

		mesh_bind(&quad);
		mesh_draw(&quad);

		char hud[128];

		if (fps_tick(&fps, dt))
		{
			snprintf(hud, sizeof(hud), "%.1f FPS (%.2f ms) %dx%d",
						fps_get_fps(&fps), fps_get_ms(&fps), gl.width, gl.height);
		}

		const float x_left = 4.0f;
		const float y_top  = 4.0f;

		const float black[4] = {0,0,0,1};
		const float white[4] = {1,1,1,1};

		text_draw((const float*)g_cam.proj, x_left+1, y_top-1, (float)gl.height, hud, black);
		text_draw((const float*)g_cam.proj, x_left, 	y_top, (float)gl.height, hud, white);

		gfx_end_frame(&gl);
	}

	mesh_destroy(&quad);
	shader_destroy(shader);
	gfx_shutdown(&gl);
	return 0;
}
