#include "game.h"

bool game_init(Game & /*game*/, SDL_Renderer * /*renderer*/) {
    return true;
}

void game_event(Game & /*game*/, const SDL_Event & /*event*/) {
}

void game_update(Game & /*game*/, float /*dt*/) {
}

void game_draw(const Game & /*game*/, SDL_Renderer *renderer) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);
}

void game_quit(Game & /*game*/) {
}
