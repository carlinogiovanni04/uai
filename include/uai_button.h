#ifndef UAI_BUTTON_H
#define UAI_BUTTON_H

#include "arena.h"
#include "renderer.h"
#include "string8.h"
#include "uai_helpers.h"

typedef enum {
    BUTTON_TYPE_NORMAL,
    BUTTON_TYPE_RADIO,
} UAIButtonType;

typedef struct {
    String8 text;
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    f32 radius;
    Color color;
    Color hovered_color;
    Color pressed_color;
    Color checked_color; // ONLY FOR RADIO BUTTONS: Color when checked
    Color text_color;
    b32 hovered;
    b32 pressed; // True while mouse is held down after pressing inside button
    b32 clicked; // True for 1 frame when released inside button
    b32 checked; // ONLY FOR RADIO BUTTONS: True = checked, false = unchecked
    UAIButtonType type;
} UAIButton;

UAIButton *uai_button_create(Arena *arena, const char *text, f32 x, f32 y, f32 width, f32 height, UAIButtonType button_type);
void uai_button_draw(Window *window, UAIButton *button);
void uai_button_update(Window *window, UAIButton *button);

#endif