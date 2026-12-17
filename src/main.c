
#include <stdio.h>
#include <SDL2/SDL.h>

int main(int argc, char *argv[]) {

    // 1. Initialiser SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("Erreur SDL : %s\n", SDL_GetError());
        return 1;
    }

    // 2. Creer la fenetre
    SDL_Window *window = SDL_CreateWindow(
        "THE SMART THIEF",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        1000,
        700,
        SDL_WINDOW_SHOWN
    );

    if (window == NULL) {
        printf("Erreur fenetre : %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    // 3. Creer le renderer
    SDL_Renderer *renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED
    );

    if (renderer == NULL) {
        printf("Erreur renderer : %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // 4. Boucle principale du jeu
    int running = 1;
    SDL_Event event;

    while (running) {

        while (SDL_PollEvent(&event)) {

            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }

        // 5. Couleur de fond
        SDL_SetRenderDrawColor(renderer, 25, 25, 40, 255);
        SDL_RenderClear(renderer);

        // 6. Afficher le resultat
        SDL_RenderPresent(renderer);
    }

    // 7. Liberer les ressources
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

