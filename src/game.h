#pragma once

#include "board.h"
#include <SDL3/SDL.h>

// Tout l'état propre au jeu (joueur, score, textures...)
struct Game {
    ChessBoard *board = nullptr;
};

// Charge les ressources du jeu. Renvoie false en cas d'erreur.
bool game_init(Game &game, SDL_Renderer *renderer);

// Appelée pour chaque événement SDL (clavier, souris...).
void game_event(Game &game, const SDL_Event &event);

// Logique du jeu. dt = temps écoulé depuis la dernière frame, en secondes.
void game_update(Game &game, float dt);

// Dessine la frame (le RenderPresent est fait par main.cpp).
void game_draw(const Game &game, SDL_Renderer *renderer);

// Libère les ressources du jeu.
// ATTENTION : appelée même si game_init a échoué (ou n'a jamais été appelée),
// donc vérifier chaque pointeur avant de le libérer.
void game_quit(Game &game);
