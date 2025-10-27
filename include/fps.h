#ifndef FPS_H
#define FPS_H

typedef struct {
    double acc;
    int    frames;
    double fps;
    double ms;
    double interval;
}
Fps;

/* Initialize the counter (default 0.5s update window). */
void fps_init(Fps *f);

/* Tick once per frame. dt = time between frames (seconds).
   Returns 1 when an update occurred (so you can print or draw it). */
int  fps_tick(Fps *f, double dt);

static inline double fps_get_fps(const Fps *f) { return f->fps; }
static inline double fps_get_ms (const Fps *f) { return f->ms; }

#endif
