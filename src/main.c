#include "arena.h"
#include "string8.h"
#include "renderer.h"
#include "input.h"

#include "uai_button.h"
#include "uai_radio.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    Arena *arena = arena_create(GB(1));
    Window *window = renderer_window_create(arena, "Hellope!", 3440, 1440);

    b32 resized = false;
    
    UAIButton *button = uai_button_create(arena, "BUTTON", 50.0f, 50.0f, 110.0f, 30.0f);
    UAIRadio  *radio =   uai_radio_create(arena, "RADIO",  50.0f, 200.0f, 110.0f, 30.0f);    
    
    renderer_init(window); 
    while (!renderer_window_should_quit(window)) {
        
        renderer_window_poll_events(window);
        
        uai_button_update(window, button);
        uai_radio_update(window, radio);
        
        if(input_key_down(window->input->keyboard, VK_ESCAPE))  { PostQuitMessage(0); }
        
        renderer_draw_begin(window, (Color){ 0.10f, 0.11f, 0.14f, 1.0f });
		
        uai_button_draw(window, button);      
        uai_radio_draw(window, radio);      
       
        
		renderer_draw_end(window);
    }
}