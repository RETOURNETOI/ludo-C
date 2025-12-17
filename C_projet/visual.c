#include <stdio.h>
#include <stdlib.h>
#include <SDL3/SDL.h>

#define CASE 50

typedef struct {
    int x_case;
    int y_case;
    SDL_Color couleur;
} Pion;

SDL_Color couleurs_depart[5] = {
    {255, 0,   0,   255},   // Rouge
    {0,   0,   255, 255},   // Bleu
    {0,   255, 0,   255},   // Vert
    {255, 0, 255,   255},   // Rose
    {255, 255, 255, 255}    // Blanc
};


void dessiner_pion(SDL_Renderer *renderer, int x_case, int y_case, SDL_Color c) {
    int pad = CASE / 4;
    SDL_FRect rect;
    rect.x = x_case * CASE + pad;
    rect.y = y_case * CASE + pad;
    rect.w = CASE - 2 * pad;
    rect.h = CASE - 2 * pad;

    SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
    SDL_RenderFillRect(renderer, &rect);
}

void dessiner_pions(SDL_Renderer *renderer, Pion *pions, int nb_pions) {
    for (int i = 0; i < nb_pions; i++) {
        dessiner_pion(renderer, pions[i].x_case, pions[i].y_case, pions[i].couleur);
    }
}

void remplir_case(SDL_Renderer *renderer, float x, float y, SDL_Color c) {
    SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
    SDL_FRect rect = { x, y, CASE, CASE };
    SDL_RenderFillRect(renderer, &rect);
}

void afficher_grille(SDL_Renderer *renderer, int taille) {
    int dim = taille * CASE;
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

    for (int x = 0; x <= dim; x += CASE)
        SDL_RenderLine(renderer, x, 0, x, dim);

    for (int y = 0; y <= dim; y += CASE)
        SDL_RenderLine(renderer, 0, y, dim, y);
}

void dessiner_zones_depart(SDL_Renderer *renderer, int taille) {
    int t = taille;
    int zone = 6;

    // rouge
    for (int i = 0; i < zone; i++)
        for (int j = 0; j < zone; j++)
                remplir_case(renderer, j * CASE, i * CASE, couleurs_depart[0]);


    for (int i = 1; i < (zone - 1); i++)
        for (int j = 1; j < (zone - 1); j++)
                remplir_case(renderer, j * CASE, i * CASE, couleurs_depart[4]);


    // bleu
    for (int i = 0; i < zone; i++)
        for (int j = (t - zone); j < t; j++)
            remplir_case(renderer, j * CASE, i * CASE, couleurs_depart[1]);

    for (int i = 1; i < (zone - 1); i++)
        for (int j = (t - zone + 1); j < (t -1); j++)
                remplir_case(renderer, j * CASE, i * CASE, couleurs_depart[4]);


    // vert
    for (int i = (t - zone); i < t; i++)
        for (int j = 0; j < zone; j++)
            remplir_case(renderer, j * CASE, i * CASE, couleurs_depart[2]);

    for (int i = (t - zone + 1); i < (t - 1); i++)
        for (int j = 1; j < (zone -1); j++)
                remplir_case(renderer, j * CASE, i * CASE, couleurs_depart[4]);


    // jaune
    for (int i = t - zone; i < t; i++)
        for (int j = t - zone; j < t; j++)
            remplir_case(renderer, j * CASE, i * CASE, couleurs_depart[3]);

    for (int i = (t - zone + 1); i < (t - 1); i++)
        for (int j = (t - zone + 1); j < (t -1); j++)
                remplir_case(renderer, j * CASE, i * CASE, couleurs_depart[4]);


}

void dessiner_chemins(SDL_Renderer *renderer, int taille) {
    int milieu = taille / 2;
    int longueur = taille / 2 - 1;

    // rouge
    for (int i = 1; i <= longueur; i++) {
        remplir_case(renderer, 1 * CASE, 6 * CASE, couleurs_depart[0]);
        remplir_case(renderer, (7 - i) * CASE, 7 * CASE, couleurs_depart[0]);
    }

    // bleu
    for (int i = 1; i <= longueur; i++) {
        remplir_case(renderer, (milieu + 1) * CASE, 1 * CASE, couleurs_depart[1]);
        remplir_case(renderer, milieu * CASE, i * CASE, couleurs_depart[1]);
    }

    // vert
    for (int i = 1; i <= longueur; i++) {
        remplir_case(renderer, (milieu - 1) * CASE, 13 * CASE, couleurs_depart[2]);
        remplir_case(renderer, milieu * CASE, (taille - i - 1) * CASE, couleurs_depart[2]);
    }

    // jaune
    for (int i = 1; i <= longueur; i++) {
        remplir_case(renderer, 13 * CASE, 8 * CASE, couleurs_depart[3]);
        remplir_case(renderer, (7 + i) * CASE, 7 * CASE, couleurs_depart[3]);
    }
}

int calculer_taille_plateau(int nb_joueurs) {
    if (nb_joueurs < 1) return -1;
    if (nb_joueurs < 4) return 15;
    if (nb_joueurs < 8) return 30;
    return -1;
}