#ifndef MYHEADER_H
#define MYHEADER_H

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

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
    char* selected_img;
} AppState;

void draw_text(AppState* as, const char* text, int len, SDL_Color color, float x_pos, float y_pos, bool large);

#endif