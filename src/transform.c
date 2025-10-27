#include <math.h>
#include "transform.h"

void t_init 		(Transform *t)
{
	glm_vec3_zero 		(t -> pos);
	glm_vec3_one 		(t -> scale);
	glm_mat4_identity 	(t -> model);
}

void t_rebuild 		(Transform *t)
{
	glm_mat4_identity 	(t -> model);
	glm_translate 		(t -> model, t -> pos);
	glm_scale 			(t -> model, t -> scale);
}

void t_translate 	(Transform *t, vec3 delta)
{
	glm_vec3_add 	(t -> pos, delta, t -> pos);
}

void t_scale 		(Transform *t, vec3 s)
{
	glm_vec3_copy 	(s, t -> scale);
}

void t_lookat 		(Transform *t, vec3 eye, vec3 center, vec3 up)
{
	mat4 view 		= GLM_MAT4_IDENTITY_INIT;
	glm_lookat 		(eye, center, up, view);
	glm_mat4_inv 	(view, t -> model);
}

void t_clamp 		(Transform *t, float width, float height)
{
	float hx 		= fabsf(t -> scale[0]);
	float hy 		= fabsf(t -> scale[1]);

	if (t -> pos[0] < hx) 			t -> pos[0] = hx;
	if (t -> pos[0] > (width-hx))  	t -> pos[0] = width - hx;
	if (t -> pos[1] < hy)  			t -> pos[1] = hy;
	if (t -> pos[1] > (height-hy))  t -> pos[1] = height - hy;

	t_rebuild(t);
}
