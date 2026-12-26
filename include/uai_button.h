#ifndef UAI_H
#define UAI_H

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
    Color     button_color;    
    Color     button_hovered_color;
    Color     button_pressed_color;
    Color     text_color;
    b32       hovered; 
    b32       pressed; // True while mouse is held down after pressing inside button
    b32       clicked; // True for 1 frame when released inside button
} UAIButton;

HEADER_IMPLEMENTATION UAIButton *uai_button_create(
    Arena *arena, const char *text, 
    f32 x, f32 y, f32 width, f32 height, f32 radius, 
    Color button_color, Color button_hovered_color, Color button_pressed_color, Color text_color)
{
    UAIButton *button = arena_push(arena, sizeof(UAIButton));
    button->text = string8_create(text);  
    button->x = x;
    button->y = y;
    button->width = width;
    button->height = height;
    button->radius = radius;
    button->button_color = button_color;
    button->button_hovered_color = button_hovered_color;
    button->button_pressed_color = button_pressed_color;
    button->text_color = text_color;
    button->hovered = false;
    button->pressed = false;
    button->clicked = false;
    return button;
}

HEADER_IMPLEMENTATION void uai_button_draw(Window *window, UAIButton *button)
{
    Color active_color = button->button_color;

    if (button->pressed) {
        active_color = button->button_pressed_color;
    } else if (button->hovered) {
        active_color = button->button_hovered_color;
    }

    renderer_draw_rectangle(window, button->x, button->y, button->width, button->height, button->radius, active_color);
    renderer_draw_text_aligned(window, button->text.data, button->x, button->y, button->width, button->height, button->text_color, TEXT_ALIGN_CENTER);

}

HEADER_IMPLEMENTATION void uai_button_update(Window *window, UAIButton *button)
{
    MouseInput *mouse = window->input->mouse;

    button->clicked = false;

    f32 mx = (f32)mouse->x;
    f32 my = (f32)mouse->y;

    button->hovered = uai_point_in_rounded_rect(mx, my, button->x, button->y, button->width, button->height, button->radius);

    // NOTE(Giovanni): Start press if left mouse button just went down while hovering
    if (button->hovered && input_mouse_pressed(mouse, MOUSE_LEFT)) {
        button->pressed = true;
    }

    // NOTE(Giovanni): Complete click if released while still hovering over the same button
    if (button->pressed && input_mouse_released(mouse, MOUSE_LEFT)) {
        if (button->hovered) {
            button->clicked = true;
        }
        button->pressed = false;
    }

    // NOTE(Giovanni): Clear pressed state if mouse isn't down anymore
    if (!input_mouse_down(mouse, MOUSE_LEFT)) {
        button->pressed = false;
    }
}

#endif
