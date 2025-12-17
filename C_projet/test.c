#include <stdio.h>
#include <stdlib.h>
#include <SDL3/SDL.h>

void afficher_grille(SDL_Renderer *renderer, int taille) {
    int carree = 50; // taille d'une case
    int dim = taille * carree;

    // Couleur des lignes (noir)
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

    // Lignes verticales
    for (int x = 0; x <= dim; x += carree) {
        SDL_RenderLine(renderer, x, 0, x, dim);
    }

    // Lignes horizontales
    for (int y = 0; y <= dim; y += carree) {
        SDL_RenderLine(renderer, 0, y, dim, y);
    }
}

int main() {
    int nb;
    printf("Veuillez entrer votre nombre de joueurs : ");
    scanf("%d", &nb);

    int taille;
    if (nb < 4)      taille = 16;
    else if (nb < 8) taille = 24;
    else {
        printf("ERREUR\n");
        return 1;
    }

    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window = SDL_CreateWindow(
        "Tableau SDL", taille * 50, taille * 50, SDL_WINDOW_RESIZABLE
    );
    SDL_Renderer *renderer = SDL_CreateRenderer(window, NULL);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // fond blanc
    SDL_RenderClear(renderer);

    afficher_grille(renderer, taille);

    SDL_RenderPresent(renderer);

    // boucle d'attente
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
