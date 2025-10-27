#ifndef CAMERA2D_H
#define CAMERA2D_H

#include <cglm/cglm.h>

typedef struct Camera2D
{
	mat4 proj;
	float znear, zfar;
} Camera2D;

void cam2d_init 	(Camera2D *c, int width, int height, float znear, float zfar);
void cam2d_resize 	(Camera2D *c, int width, int height);

#endif
