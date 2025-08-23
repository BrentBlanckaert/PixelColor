#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "Draw.h"

void draw_text(AppState* as, const char* text, int len, SDL_Color color, float x_pos, float y_pos, bool large) {
    SDL_Surface* surf = TTF_RenderText_Solid(large ? as->font_large : as->font, text, len, color);
    SDL_Texture* tex = SDL_CreateTextureFromSurface(as->renderer, surf);


    SDL_FRect dst = { x_pos - surf->w / 2.0f, y_pos, surf->w, surf->h };
    SDL_RenderTexture(as->renderer, tex, NULL, &dst);
    SDL_DestroyTexture(tex);
    SDL_DestroySurface(surf);
}