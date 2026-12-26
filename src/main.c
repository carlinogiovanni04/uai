#include "arena.h"
#include "string8.h"
#include "renderer.h"
#include "input.h"

#include "uai_button.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    Arena *arena = arena_create(GB(1));
    Window *window = renderer_window_create(arena, "Hellope!", 3440, 1440);

    b32 resized = false;
    
       UAIButton *button = uai_button_create(
            arena, "Click me!",
            50.0f, 50.0f, 110.0f, 30.0f, 4.0f,
            (Color){ 0.23f, 0.51f, 0.96f, 1.0f }, // Normal:  #3B82F6
            (Color){ 0.38f, 0.65f, 0.98f, 1.0f }, // Hovered: #60A5FA
            (Color){ 0.15f, 0.39f, 0.92f, 1.0f }, // Pressed: #2563EB
            (Color){ 1.00f, 1.00f, 1.00f, 1.0f }  // Text:    Crisp White
    );

    renderer_init(window); 
    while (!renderer_window_should_quit(window)) {
        
        renderer_window_poll_events(window);
        
        uai_button_update(window, button);

        if(input_key_down(window->input->keyboard, VK_ESCAPE))  { PostQuitMessage(0); }
        
        renderer_draw_begin(window, (Color){ 0.10f, 0.11f, 0.14f, 1.0f });
        uai_button_draw(window, button);
        renderer_draw_end(window);
    }
    

}