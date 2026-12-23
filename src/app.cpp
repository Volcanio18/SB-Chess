#include "app.h"

#include "config.h"

bool app_init(AppState &app) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init a échoué: %s", SDL_GetError());
        return false;
    }

    if (!SDL_CreateWindowAndRenderer(GAME_TITLE, WIDTH, HEIGHT, 0, &app.window, &app.renderer)) {
        SDL_Log("SDL_CreateWindowAndRenderer a échoué: %s", SDL_GetError());
        return false;
    }

    // Pas bloquant : sans VSync le jeu tourne quand même, il consomme juste plus de CPU.
    if (!SDL_SetRenderVSync(app.renderer, 1)) {
        SDL_Log("VSync indisponible: %s", SDL_GetError());
    }

    return true;
}

void app_reset_clock(AppState &app) {
    app.last_ticks = SDL_GetTicksNS();
}

float app_tick(AppState &app) {
    Uint64 now = SDL_GetTicksNS();
    float dt = static_cast<float>(now - app.last_ticks) / SDL_NS_PER_SECOND;
    app.last_ticks = now;
    return dt;
}

void app_quit(AppState &app) {
    if (app.renderer) {
        SDL_DestroyRenderer(app.renderer);
        app.renderer = nullptr;
    }
    if (app.window) {
        SDL_DestroyWindow(app.window);
        app.window = nullptr;
    }
}
