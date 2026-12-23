#pragma once

#include <SDL3/SDL.h>

#include "game.h"

struct AppState {
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;

    Uint64 last_ticks = 0;

    Game game;
};

// Initialise SDL, crée la fenêtre et le renderer. Renvoie false en cas d'erreur.
bool app_init(AppState &app);

// Remet l'horloge à maintenant (à appeler juste avant la première frame).
void app_reset_clock(AppState &app);

// Renvoie le temps écoulé depuis le dernier appel, en secondes.
float app_tick(AppState &app);

// Détruit le renderer et la fenêtre (sans danger si l'init a échoué).
void app_quit(AppState &app);
