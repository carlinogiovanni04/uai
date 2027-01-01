#include "uai.h"
#include "renderer.h"

#include <math.h>

b32 uai_point_in_rounded_rect(f32 mx, f32 my, f32 x, f32 y, f32 w, f32 h, f32 radius)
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

UAIContext *uai_context_create(Arena *arena, Window *window)
{
    UAIContext *context = arena_push(arena, sizeof(UAIContext));
    context->arena = arena;
    context->elements = arena_push(arena, sizeof(UAIElement *) * UAI_MAX_ELEMENTS);
    context->element_count = 0;
    context->window = window;
    return context;
}

UAIElement *uai_element_get_from_id(UAIContext *ctx, i32 id)
{
    for (i32 i = 0; i < ctx->element_count; ++i)
    {
        if (ctx->elements[i] && ctx->elements[i]->id == id) { return ctx->elements[i]; }
    }
    return NULL;
}

void uai_context_draw(UAIContext *ctx)
{
    for (i32 i = 0; i < ctx->element_count; ++i)
    {
        UAIElement *e = ctx->elements[i];
        if (!e) { continue; }

        switch (e->type)
        {
        case ELEMENT_TYPE_BUTTON_NORMAL:
        case ELEMENT_TYPE_BUTTON_RADIO:
        {
            UAIElement *button = e;

            if (button->pressed) { button->current_color = button->pressed_color; }
            else if (button->checked) { button->current_color = button->checked_color; }
            else if (button->hovered) { button->current_color = button->hovered_color; }
            else { button->current_color = button->color; }

            renderer_draw_rectangle(
                ctx->window,
                button->x,
                button->y,
                button->width,
                button->height,
                button->radius,
                button->current_color,
                true
            );
            renderer_draw_text_aligned(
                ctx->window,
                (char *)button->text.data,
                button->x,
                button->y,
                button->width,
                button->height,
                button->text_color,
                TEXT_ALIGN_CENTER
            );
        } break;
        }
    }
}

void uai_context_update(UAIContext *ctx)
{
    MouseInput *mouse = ctx->window->input->mouse;
    f32 mx = (f32)mouse->x;
    f32 my = (f32)mouse->y;

    for (i32 i = 0; i < ctx->element_count; ++i)
    {
        UAIElement *e = ctx->elements[i];
        if (!e) { continue; }
        e->clicked = false;

        switch (e->type)
        {
        case ELEMENT_TYPE_BUTTON_NORMAL:
        {
            UAIElement *button = e;
            button->hovered = uai_point_in_rounded_rect(mx, my, button->x, button->y, button->width, button->height, button->radius);

            // NOTE(Giovanni): Start press if left mouse button just went down while hovering.
            if (button->hovered && input_mouse_pressed(mouse, MOUSE_LEFT))
            {
                button->pressed = true;
            }

            // NOTE(Giovanni): Complete click if released while still hovering over the same button.
            if (button->pressed && input_mouse_released(mouse, MOUSE_LEFT))
            {
                if (button->hovered)
                {
                    button->clicked = true;
                }
                button->pressed = false;
            }

            // NOTE(Giovanni): Clear pressed state if mouse isn't down anymore.
            if (!input_mouse_down(mouse, MOUSE_LEFT))
            {
                button->pressed = false;
            }
        } break;

        case ELEMENT_TYPE_BUTTON_RADIO:
        {
            UAIElement *button = e;
            button->hovered = uai_point_in_rounded_rect(mx, my, button->x, button->y, button->width, button->height, button->radius);

            b32 down = input_mouse_down(mouse, MOUSE_LEFT);
            if (button->hovered && input_mouse_pressed(mouse, MOUSE_LEFT))
            {
                button->pressed = true;
            }
            else if (button->pressed && !down)
            {
                if (button->hovered)
                {
                    button->clicked = true;
                    button->checked = !button->checked;
                }
                button->pressed = false;
            }
        } break;
        }
    }
}

UAIElement *uai_element_add(UAIContext *ctx, UAIElementType type, const char *text, f32 x, f32 y, f32 width, f32 height)
{
    if (ctx->element_count >= UAI_MAX_ELEMENTS) { return NULL; }

    UAIElement *e = (UAIElement *)arena_push(ctx->arena, sizeof(UAIElement));
    if (!e) { return NULL; }

    i32 id = ctx->element_count;
    e->id = id;
    e->text = string8_create(text);
    e->x = x;
    e->y = y;
    e->width = width;
    e->height = height;
    e->radius = 0.0f;
    e->color = (Color){0.22f, 0.25f, 0.31f, 1.0f};         // unchecked slate
    e->hovered_color = (Color){0.30f, 0.34f, 0.42f, 1.0f}; // hover highlight
    e->pressed_color = (Color){0.15f, 0.39f, 0.92f, 1.0f}; // active press
    e->checked_color = (Color){0.15f, 0.39f, 0.92f, 1.0f}; // same as pressed
    e->current_color = e->color;
    e->text_color = (Color){1.00f, 1.00f, 1.00f, 1.0f};
    e->hovered = false;
    e->pressed = false;
    e->clicked = false;
    e->checked = false;
    e->type = type;

    ctx->elements[id] = e;
    ctx->element_count++;
    return e;
}
