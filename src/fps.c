#include "fps.h"

void fps_init(Fps *f)
{
    if (!f) return;
    f -> acc = 0.0;
    f -> frames = 0;
    f -> fps = 0.0;
    f -> ms  = 0.0;
    f -> interval = 0.5;   /* half-second smoothing window */
}

int fps_tick(Fps *f, double dt)
{
    if (!f) return 0;
    f -> acc += dt;
    f -> frames++;

    if (f -> acc >= f->interval) {
        f -> fps = f -> frames / f -> acc;
        f -> ms  = (f -> acc / f -> frames) * 1000.0;
        f -> acc = 0.0;
        f -> frames = 0;
        return 1;
    }
    return 0;
}
