#ifndef UAI_H
#define UAI_H

#include "renderer.h"
#include "string8.h"
#include "types.h"

#include <math.h>

#define UAI_MAX_ELEMENTS 256

typedef enum {
    ELEMENT_TYPE_BUTTON_NORMAL,
    ELEMENT_TYPE_BUTTON_RADIO
} UAIElementType;

typedef struct {
    i32 id;
    UAIElementType type;
    String8 text;
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    f32 radius;
    Color color;
    Color current_color;
    Color hovered_color;
    Color pressed_color;
    Color checked_color; // ONLY FOR RADIO BUTTONS: Color when checked
    Color text_color;
    b32 hovered;
    b32 pressed; // True while mouse is held down after pressing inside button
    b32 clicked; // True for 1 frame when released inside button
    b32 checked; // ONLY FOR RADIO BUTTONS: True = checked, false = unchecked
} UAIElement;

typedef struct {
    Arena *arena;
    Window *window;
    UAIElement **elements;
    i32         element_count;
} UAIContext;



b32         uai_point_in_rounded_rect(f32 mx, f32 my, f32 x, f32 y, f32 w, f32 h, f32 radius);
UAIElement *uai_element_add(UAIContext *ctx, UAIElementType type, const char *text, f32 x, f32 y, f32 width, f32 height);
UAIElement *uai_element_get_from_id(UAIContext *ctx, i32 id);

UAIContext *uai_context_create(Arena *arena, Window *window);
void        uai_context_draw  (UAIContext *context);
void        uai_context_update(UAIContext *context);



#endif
