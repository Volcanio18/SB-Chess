#pragma once

#include <SDL3/SDL.h>

#include "game.h"

struct AppState {
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;

    Game game;
};

// Initialise SDL, crée la fenêtre et le renderer. Renvoie false en cas d'erreur.
bool app_init(AppState &app);

// Détruit le renderer et la fenêtre (sans danger si l'init a échoué).
void app_quit(AppState &app);
