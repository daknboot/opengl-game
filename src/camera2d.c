#include "camera2d.h"

void cam2d_init 	(Camera2D *c, int width, int height, float znear, float zfar)
{
	if (!c) return;
	c -> znear = znear;
	c -> zfar = zfar;
	glm_ortho(0.0f, (float)width, 0.0f, (float)height, znear, zfar, c -> proj);
}

void cam2d_resize 	(Camera2D *c, int width, int height)
{
	if (!c) return;
	glm_ortho(0.0f, (float)width, 0.0f, (float)height, c -> znear, c -> zfar, c -> proj);
}
