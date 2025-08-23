/* clear.c ... */

/*
 * This example code creates an SDL window and renderer, and then clears the
 * window to a different color every frame, so you'll effectively get a window
 * that's smoothly fading between colors.
 *
 * This code is public domain. Feel free to use it for any purpose!
 */

#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include "Draw.h"
#include <algorithm>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>



 /* We will use this renderer to draw into this window every frame. */

static const SDL_DialogFileFilter filters[] = {
    { "PNG images",  "png" },
    { "JPEG images", "jpg;jpeg" },
    { "All images",  "png;jpg;jpeg" },
};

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

static void SDLCALL callback(void* userdata, const char* const* filelist, int filter)
{   
    AppState* as = (AppState*)userdata;
    if (!filelist) {
        SDL_Log("An error occured: %s", SDL_GetError());
        return;
    }
    else if (!*filelist) {
        SDL_Log("The user did not select any file.");
        SDL_Log("Most likely, the dialog was canceled.");
        return;
    }

    if (*filelist) {
        SDL_Log("Full path to selected file: '%s'", *filelist);
        as->selected_img = (char*)*filelist;
    }

    if (filter < 0) {
        SDL_Log("The current platform does not support fetching "
            "the selected filter, or the user did not select"
            " any filter.");
    }
    else if (filter < SDL_arraysize(filters)) {
        SDL_Log("The filter selected by the user is '%s' (%s).",
            filters[filter].pattern, filters[filter].name);
    }
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event)
{   
    AppState* as = (AppState*)appstate;
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
    } else if (event->type == SDL_EVENT_KEY_DOWN) {
        if (as->state == STATE_MENU) {
			if (event->key.key == SDLK_UP || event->key.key == SDLK_W || event->key.key == SDLK_Z) { // Z for AZERTY keyboards
                as->selected = (as->selected + 1) % 2;
            }
            else if (event->key.key == SDLK_DOWN || event->key.key == SDLK_S) {
                as->selected = (as->selected + 1) % 2;
            }
            else if (event->key.key == SDLK_RETURN || event->key.key == SDLK_KP_ENTER) {
                if (as->selected == 0) {
                    as->state = STATE_GAME;
                }
                else {
                    return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
                }
            }
        }
        else if (as->state == STATE_GAME) {
            if (event->key.key == SDLK_ESCAPE) {
                as->state = STATE_MENU;
            } else if (event->key.key == SDLK_RETURN || event->key.key == SDLK_KP_ENTER) {
                if (as->selected == 0) {
                    SDL_ShowOpenFileDialog(callback, as, NULL, filters, 3, NULL, false);
                }
            }
        }
	}
    return SDL_APP_CONTINUE;  /* carry on with the program! */
}



/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void* appstate)
{
    int winW, winH;
    AppState* as = (AppState*)appstate;
    SDL_GetWindowSize(as->window, &winW, &winH);


    if (as->state == STATE_MENU) {
		const char* title = "PixelColor";
        const char* items[] = {"Start Game", "Quit" };
        const int len[] = { 10, 4 };

        SDL_SetRenderDrawColor(as->renderer, 0, 0, 0, 255);
        SDL_RenderClear(as->renderer);
        draw_text(as, title, 10, SDL_Color({0, 255, 0, 255}), winW / 2.0f, winH / 4, true);

        
        for (int i = 0; i < 2; i++) {
            SDL_Color color = (i % 2 == as->selected) ? SDL_Color({ 255, 0, 0, 255 }) : SDL_Color({ 255, 255, 255, 255 });
            draw_text(as, items[i], len[i], color, winW / 2.0f, winH / 2 + i * 60, false);
        }
        SDL_RenderPresent(as->renderer);
    }
    else {
        SDL_SetRenderDrawColorFloat(as->renderer, 255, 255, 255, SDL_ALPHA_OPAQUE_FLOAT);

        SDL_RenderClear(as->renderer);
        if (as->selected_img) {
            SDL_Surface* img_surf = IMG_Load(as->selected_img);
            SDL_Surface* converted = SDL_ConvertSurface(img_surf, SDL_PIXELFORMAT_RGBA32);
            if (img_surf) {

                float smallW = img_surf->w / 2;
                float smallH = img_surf->h / 2;

                SDL_Surface* small_surf = SDL_CreateSurface(smallW, smallH, img_surf->format);
                SDL_Log("Format is %d", img_surf->format);
                Uint32* pixels = (Uint32*)small_surf->pixels;

                // for (int i = 0; i < img_surf->w; i = i + 2) {
                //     for (int j = 0; j < img_surf->h; j = j + 2)
                //     {
                // 
                //     }
                // }

                int imgW = img_surf->w;
                int imgH = img_surf->h;
                float maxSize = std::min(std::min(winH/1.5, winW/1.5), 900.0);
                float scale = std::min(maxSize / imgW, maxSize / imgH);

                SDL_FRect src = { 0, 0, imgW / 2, imgH / 2 };

                float drawW = imgW * scale;
                float drawH = imgH * scale;

                SDL_Texture* img_tex = SDL_CreateTextureFromSurface(as->renderer, img_surf);
                SDL_FRect dst = { (winW - drawW) / 2.0f, (winH - drawH) / 4, drawW, drawH };
                SDL_RenderTexture(as->renderer, img_tex, NULL, &dst);
                SDL_DestroyTexture(img_tex);
                SDL_DestroySurface(img_surf);
                SDL_DestroySurface(small_surf);
            }
		}

        const char* title = "PixelColor";
        draw_text(as, "Select Picture", 14, (as->selected == 0) ? SDL_Color({ 255, 0, 0, 255 }) : SDL_Color({ 0, 0, 0, 255 }), winW / 2.0f, winH * 3 / 4, false);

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
