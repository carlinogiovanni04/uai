#ifndef UAI_HELPERS_H
#define UAI_HELPERS_H

#include <math.h>

HEADER_IMPLEMENTATION b32 uai_point_in_rounded_rect(f32 mx, f32 my, f32 x, f32 y, f32 w, f32 h, f32 radius)
{
    if (mx < x || mx > x + w || my < y || my > y + h) { return false; }
    if (radius <= 0.0f) { return true; }

    f32 max_r = fminf(w * 0.5f, h * 0.5f);
    if (radius > max_r) { radius = max_r; }

    f32 closest_x = fmaxf(x + radius, fminf(mx, x + w - radius));
    f32 closest_y = fmaxf(y + radius, fminf(my, y + h - radius));

    f32 dx = mx - closest_x;
    f32 dy = my - closest_y;
    return (dx * dx + dy * dy) <= (radius * radius);
}

#endif