#ifndef VISUAL_H
#define VISUAL_H

#include <SDL3/SDL.h>

#define CASE 50

typedef struct {
    int x_case;
    int y_case;
    SDL_Color couleur;
} Pion;

extern SDL_Color couleurs_depart[5];

void dessiner_pion(SDL_Renderer *renderer, int x_case, int y_case, SDL_Color c);
void dessiner_pions(SDL_Renderer *renderer, Pion *pions, int nb_pions);
void remplir_case(SDL_Renderer *renderer, float x, float y, SDL_Color c);
void afficher_grille(SDL_Renderer *renderer, int taille);
void dessiner_zones_depart(SDL_Renderer *renderer, int taille);
void dessiner_chemins(SDL_Renderer *renderer, int taille);

int calculer_taille_plateau(int nb_joueurs);

#endif
