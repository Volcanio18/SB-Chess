#include "game.h"
#include "SDL3/SDL_rect.h"
#include "board.h"
#include "config.h"
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_surface.h>

bool game_init(Game & game, SDL_Renderer * /*renderer*/) {
    game.board = new ChessBoard {8};
    return true;
}

void game_event(Game & /*game*/, const SDL_Event & /*event*/) {
}

void game_update(Game & /*game*/, float /*dt*/) {
}

void game_draw(const Game & game, SDL_Renderer *renderer) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    // Assume that WIDTH = HEIGHT
    const int CELL_SIZE = WIDTH / game.board->size();

    for (int y = 0; y < game.board->size(); y++) {
        for (int x = 0; x < game.board->size(); x++) {
            SDL_Color col {((x + y) % 2 == 0 ) ? SDL_Color {76, 125, 179, SDL_ALPHA_OPAQUE} : SDL_Color {198, 203, 214, SDL_ALPHA_OPAQUE}};
            SDL_SetRenderDrawColor(renderer, col.r, col.g, col.b, col.a);

            SDL_FRect rect {
                static_cast<float>(x * CELL_SIZE),
                static_cast<float>(y * CELL_SIZE),
                static_cast<float>(CELL_SIZE),
                static_cast<float>(CELL_SIZE)
            };

            SDL_RenderFillRect(renderer, &rect);
        }
    }

    SDL_RenderPresent(renderer);
}

void game_quit(Game & game) {
    if (game.board) {delete game.board;}
}
