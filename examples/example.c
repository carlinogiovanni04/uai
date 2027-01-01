#include "arena.h"
#include "input.h"
#include "renderer.h"

#include "uai.h"

int main(void)
{
    Arena *arena = arena_create(GB(1));
    Window *window = renderer_window_create(arena, "Hellope!", 3440, 1440);
    UAIContext *ctx =    uai_context_create(arena, window);
    UAIElement *button = uai_element_add(ctx, ELEMENT_TYPE_BUTTON_NORMAL, "BUTTON", 50.0f, 50.0f, 110.0f, 30.0f);
    UAIElement *radio =  uai_element_add(ctx,ELEMENT_TYPE_BUTTON_RADIO, "RADIO", 50.0f, 100.0f, 110.0f, 30.0f);

    
    
    renderer_init(window);
    while (!renderer_window_should_quit(window)) {

        renderer_window_poll_events(window);

        uai_context_update(ctx);
        
        if (input_key_down(window->input->keyboard, SCANCODE_ESCAPE)) {
            exit(0);
        }

        renderer_draw_begin(window, (Color){0.10f, 0.11f, 0.14f, 1.0f});

        uai_context_draw(ctx);
        
        renderer_draw_end(window);
    }
    arena_destroy(arena);
    return 0;
}
