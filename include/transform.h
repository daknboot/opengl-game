#ifndef TRANSFORM_H
#define TRANSFORM_H

#include <cglm/cglm.h>

typedef struct
{
	vec3 pos;
	vec3 scale;
	mat4 model;
}
Transform;

void t_init 	(Transform *t);
void t_rebuild 	(Transform *t);
void t_translate(Transform *t, vec3 delta);
void t_scale 	(Transform *t, vec3 s);

void t_set_trs 	(Transform *t, vec3 T, vec3 Rxyz_deg, vec3 S);
void t_lookat 	(Transform *t, vec3 eye, vec3 center, vec3 up);
void t_clamp 	(Transform *t, float width, float height);

#endif
