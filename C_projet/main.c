#include <stdio.h>
#include <stdlib.h>
#include <SDL3/SDL.h>

#include "visual.h"

int main() {
    int nb;
    printf("Veuillez entrer votre nombre de joueurs : ");
    scanf("%d", &nb);

    int taille = calculer_taille_plateau(nb);
    if (taille == -1) {
        printf("ERREUR : nombre de joueurs invalide.");
        return 1;
    }

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("Erreur SDL : %s", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "Plateau Ludo", taille * CASE, taille * CASE, SDL_WINDOW_RESIZABLE
    );
    SDL_Renderer *renderer = SDL_CreateRenderer(window, NULL);

    Pion pions[] = {
        // ROUGE
        {1, 1, couleurs_depart[0]},
        {4, 1, couleurs_depart[0]},
        {1, 4, couleurs_depart[0]},
        {4, 4, couleurs_depart[0]},

        // BLEU
        {10, 1, couleurs_depart[1]},
        {13, 1, couleurs_depart[1]},
        {10, 4, couleurs_depart[1]},
        {13, 4, couleurs_depart[1]},

        // VERT
        {1, 10, couleurs_depart[2]},
        {4, 10, couleurs_depart[2]},
        {1, 13, couleurs_depart[2]},
        {4, 13, couleurs_depart[2]},

        // JAUNE
        {10, 10, couleurs_depart[3]},
        {13, 10, couleurs_depart[3]},
        {10, 13, couleurs_depart[3]},
        {13, 13, couleurs_depart[3]},
    };

    int nb_pions = sizeof(pions) / sizeof(Pion);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    dessiner_zones_depart(renderer, taille);
    dessiner_chemins(renderer, taille);
    afficher_grille(renderer, taille);
    dessiner_pions(renderer, pions, nb_pions);

    SDL_RenderPresent(renderer);

    int quit = 0;
    SDL_Event e;
    while (!quit) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT)
                quit = 1;
        }
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
