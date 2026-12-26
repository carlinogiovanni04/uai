#ifndef UI_RADIO_H
#define UI_RADIO_H

#include "string8.h"
#include "arena.h"
#include "renderer.h"
#include "uai_helpers.h"

typedef struct {
    String8   text;
    f32       x;
    f32       y;
    f32       width;
    f32       height;
    f32       radius;
    Color     color;
    Color     hovered_color;
    Color     pressed_color;
    Color     checked_color;
    Color     text_color;
    b32       hovered;
    b32       pressed;   // True only while LMB is held after starting inside
    b32       clicked;   // True for 1 frame when released inside
    b32       checked;   // True = checked, false = unchecked
} UAIRadio;

HEADER_IMPLEMENTATION UAIRadio *uai_radio_create(Arena *arena, const char *text, f32 x, f32 y, f32 width, f32 height)
{
    UAIRadio *radio = arena_push(arena, sizeof(UAIRadio));
    radio->text = string8_create(text);
    radio->x = x;
    radio->y = y;
    radio->width = width;
    radio->height = height;
    radio->radius = 0.0f;
    radio->color         = (Color){ 0.22f, 0.25f, 0.31f, 1.0f }; // unchecked slate
    radio->hovered_color = (Color){ 0.30f, 0.34f, 0.42f, 1.0f }; // hover highlight
    radio->pressed_color = (Color){ 0.15f, 0.39f, 0.92f, 1.0f }; // active press
    radio->checked_color = (Color){ 0.15f, 0.39f, 0.92f, 1.0f }; // same as pressed
    radio->text_color =    (Color){ 1.00f, 1.00f, 1.00f, 1.0f };
    radio->hovered = false;
    radio->pressed = false;
    radio->clicked = false;
    radio->checked = false;
    return radio;
}

HEADER_IMPLEMENTATION void uai_radio_draw(Window *window, UAIRadio *radio)
{
    Color active_color = radio->color;

    if (radio->pressed) {
        active_color = radio->pressed_color;
    } else if (radio->checked) {
        active_color = radio->checked_color;
    } else if (radio->hovered) {
        active_color = radio->hovered_color;
    }

    renderer_draw_rectangle(window, radio->x, radio->y, radio->width, radio->height, radio->radius, active_color);
    renderer_draw_text_aligned(window, radio->text.data, radio->x, radio->y, radio->width, radio->height, radio->text_color, TEXT_ALIGN_CENTER);
}
HEADER_IMPLEMENTATION void uai_radio_update(Window *window, UAIRadio *radio)
{
    MouseInput *mouse = window->input->mouse;

    radio->clicked = false;

    f32 mx = (f32)mouse->x;
    f32 my = (f32)mouse->y;

    radio->hovered = uai_point_in_rounded_rect(
        mx, my, radio->x, radio->y, radio->width, radio->height, radio->radius
    );

    b32 down = input_mouse_down(mouse, MOUSE_LEFT);

    if (radio->hovered && input_mouse_pressed(mouse, MOUSE_LEFT)) {
        radio->pressed = true;
    } else if (radio->pressed && !down) {
        if (radio->hovered) {
            radio->clicked = true;
            radio->checked = !radio->checked;
        }
        radio->pressed = false;
    }
}
#endif