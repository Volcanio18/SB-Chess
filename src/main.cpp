#define SDL_MAIN_USE_CALLBACKS

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "app.h"
#include "game.h"

SDL_AppResult SDL_AppInit(void **appstate, int /*argc*/, char* /*argv*/[]) {
    AppState *state = new AppState{};
    *appstate = state;

    if (!app_init(*state)) return SDL_APP_FAILURE;
    if (!game_init(state->game, state->renderer)) return SDL_APP_FAILURE;

    // Après game_init : le temps de chargement ne doit pas compter dans le premier dt.
    app_reset_clock(*state);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    if (event->type == SDL_EVENT_QUIT) return SDL_APP_SUCCESS;
    if (event->type == SDL_EVENT_KEY_DOWN && event->key.scancode == SDL_SCANCODE_ESCAPE) return SDL_APP_SUCCESS;

    AppState *state = static_cast<AppState*>(appstate);
    game_event(state->game, *event);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate) {
    AppState *state = static_cast<AppState*>(appstate);

    float dt = app_tick(*state);
    game_update(state->game, dt);

    game_draw(state->game, state->renderer);
    SDL_RenderPresent(state->renderer);

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult /*result*/) {
    AppState *state = static_cast<AppState*>(appstate);
    if (!state) return;

    game_quit(state->game);  // avant app_quit : les textures dépendent du renderer
    app_quit(*state);

    delete state;
}
