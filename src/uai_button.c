#include "uai_button.h"

UAIButton *uai_button_create(Arena *arena, const char *text, f32 x, f32 y, f32 width, f32 height, UAIButtonType button_type) {
    UAIButton *button = arena_push(arena, sizeof(UAIButton));
    button->text = string8_create(text);
    button->x = x;
    button->y = y;
    button->width = width;
    button->height = height;
    button->radius = 0.0f;
    button->color = (Color){0.22f, 0.25f, 0.31f, 1.0f};         // unchecked slate
    button->hovered_color = (Color){0.30f, 0.34f, 0.42f, 1.0f}; // hover highlight
    button->pressed_color = (Color){0.15f, 0.39f, 0.92f, 1.0f}; // active press
    button->checked_color = (Color){0.15f, 0.39f, 0.92f, 1.0f}; // same as pressed
    button->text_color = (Color){1.00f, 1.00f, 1.00f, 1.0f};
    button->hovered = false;
    button->pressed = false;
    button->clicked = false;
    button->checked = false;
    button->type = button_type;
    return button;
}

void uai_button_draw(Window *window, UAIButton *button)

{
    Color active_color = button->color;

    if (button->pressed) { active_color = button->pressed_color; }
    else if (button->checked) { active_color = button->checked_color; }
    else if (button->hovered) { active_color = button->hovered_color; }

    renderer_draw_rectangle(window, button->x, button->y, button->width, button->height, button->radius, active_color);
    renderer_draw_text_aligned(window, (char *)button->text.data, button->x, button->y, button->width, button->height, button->text_color, TEXT_ALIGN_CENTER);
}

void uai_button_update(Window *window, UAIButton *button) {
    MouseInput *mouse = window->input->mouse;

    button->clicked = false;

    f32 mx = (f32)mouse->x;
    f32 my = (f32)mouse->y;

    button->hovered = uai_point_in_rounded_rect(mx, my, button->x, button->y, button->width, button->height, button->radius);
    switch (button->type) {
        case BUTTON_TYPE_NORMAL:
            {
                // NOTE(Giovanni): Start press if left mouse button just went down while
                // hovering
                if (button->hovered && input_mouse_pressed(mouse, MOUSE_LEFT))
                {
                    button->pressed = true;
                }

            // NOTE(Giovanni): Complete click if released while still hovering over the
            // same button
            if (button->pressed && input_mouse_released(mouse, MOUSE_LEFT))
            {
                if (button->hovered) {
                    button->clicked = true;
                }
                button->pressed = false;
            }

            // NOTE(Giovanni): Clear pressed state if mouse isn't down anymore
            if (!input_mouse_down(mouse, MOUSE_LEFT))
            {
                button->pressed = false;
            }
        } break;

        case BUTTON_TYPE_RADIO:
            {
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