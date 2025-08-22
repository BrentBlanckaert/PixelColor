/* clear.c ... */

/*
 * This example code creates an SDL window and renderer, and then clears the
 * window to a different color every frame, so you'll effectively get a window
 * that's smoothly fading between colors.
 *
 * This code is public domain. Feel free to use it for any purpose!
 */

#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_ttf/SDL_ttf.h>

 /* We will use this renderer to draw into this window every frame. */


typedef enum {
    STATE_MENU,
    STATE_GAME,
    STATE_QUIT
} GameState;

typedef struct {
    SDL_Window* window;
    SDL_Renderer* renderer;
    TTF_Font* font;
    TTF_Font* font_large;
    GameState state;
    int selected; // which menu item is highlighted
} AppState;

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[])
{
    SDL_SetAppMetadata("Example Renderer Clear", "1.0", "com.example.renderer-clear");

    if (!SDL_Init(SDL_INIT_VIDEO| SDL_INIT_EVENTS) || !TTF_Init()) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    AppState* as = (AppState*)SDL_calloc(1, sizeof(AppState));
	

    if (!SDL_CreateWindowAndRenderer(
            "PixelColor", 640, 480, 
            SDL_WINDOW_RESIZABLE, 
            &(as->window), &(as->renderer))
        ) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    as->state = STATE_MENU;
    as->font = TTF_OpenFont("AovelSansRounded-rdDL.ttf", 32);
    as->font_large = TTF_OpenFont("AovelSansRounded-rdDL.ttf", 48);

    *appstate = as;
    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event)
{   
    AppState* as = (AppState*)appstate;
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
    }
    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

void draw_text(AppState* as, const char* text, int len, SDL_Color color, float x_pos, float y_pos, bool large) {
    SDL_Surface* surf = TTF_RenderText_Solid(large ? as->font_large : as->font, text, len, color);
    SDL_Texture* tex = SDL_CreateTextureFromSurface(as->renderer, surf);
    

    SDL_FRect dst = { x_pos - surf->w / 2.0f, y_pos, surf->w, surf->h };
    SDL_RenderTexture(as->renderer, tex, NULL, &dst);
    SDL_DestroyTexture(tex);
    SDL_DestroySurface(surf);
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void* appstate)
{
    int winW, winH;
    AppState* as = (AppState*)appstate;
    SDL_GetWindowSize(as->window, &winW, &winH);


    if (as->state == STATE_MENU) {
        const char* items[] = { "PixelColor", "Start Game", "Quit" };
        const int len[] = { 10, 10, 4 };

        SDL_SetRenderDrawColor(as->renderer, 0, 0, 0, 255);
        SDL_RenderClear(as->renderer);
        draw_text(as, items[0], len[0], SDL_Color({0, 255, 0, 255}), winW / 2.0f, winH / 4, true);

        
        for (int i = 1; i < 3; i++) {
            SDL_Color color = ((i - 1) % 3 == as->selected) ? SDL_Color({ 255, 0, 0, 255 }) : SDL_Color({ 255, 255, 255, 255 });
            draw_text(as, items[i], len[i], color, winW / 2.0f, winH / 2 + i * 60, false);

        }
        SDL_RenderPresent(as->renderer);
    }
    else {
        const double now = ((double)SDL_GetTicks()) / 1000.0;  /* convert from milliseconds to seconds. */
        /* choose the color for the frame we will draw. The sine wave trick makes it fade between colors smoothly. */
        const float red = (float)(0.5 + 0.5 * SDL_sin(now));
        const float green = (float)(0.5 + 0.5 * SDL_sin(now + SDL_PI_D * 2 / 3));
        const float blue = (float)(0.5 + 0.5 * SDL_sin(now + SDL_PI_D * 4 / 3));
        SDL_SetRenderDrawColorFloat(as->renderer, red, green, blue, SDL_ALPHA_OPAQUE_FLOAT);  /* new color, full alpha. */

        /* clear the window to the draw color. */
        SDL_RenderClear(as->renderer);

        /* put the newly-cleared rendering on the screen. */
        SDL_RenderPresent(as->renderer);
    }
    

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

void SDL_AppQuit(void* appstate, SDL_AppResult result)
{
    AppState* as = (AppState*)appstate;
    SDL_free(as);
    SDL_Quit();
}
