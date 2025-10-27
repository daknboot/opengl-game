#ifndef TEXT_H
#define TEXT_H

#include <glad/gl.h>
#include <cglm/cglm.h>

int  text_init(void);

void text_draw(const float *proj, float x, float y_top, float screen_h, const char *s, const float color[4]);

#endif
