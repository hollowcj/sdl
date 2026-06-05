#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>

int main(int argc, char* argv[])
{
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window* window = SDL_CreateWindow(
        "SDL3 Test",
        1600,
        900,
        0
    );

    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

    // ---------------- IMAGES ----------------

    SDL_Surface* surface1 = IMG_Load("C:/Users/my/Downloads/1.png");
    SDL_Texture* texture1 = SDL_CreateTextureFromSurface(renderer, surface1);
    SDL_DestroySurface(surface1);

    SDL_Surface* surface2 = IMG_Load("C:/Users/my/Downloads/2.png");
    SDL_Texture* texture2 = SDL_CreateTextureFromSurface(renderer, surface2);
    SDL_DestroySurface(surface2);

    SDL_Surface* surface3 = IMG_Load("C:/Users/my/Downloads/3.png");
    SDL_Texture* texture3 = SDL_CreateTextureFromSurface(renderer, surface3);
    SDL_DestroySurface(surface3);

    // ---------------- SHADOWS ----------------

    SDL_FRect shadow1 = { 198, 308, 380, 227 };
    SDL_FRect shadow2 = { 618, 308, 380, 227 };
    SDL_FRect shadow3 = { 1038, 308, 380, 227 };

    // ---------------- FRAMES ----------------

    SDL_FRect frame1 = { 190, 300, 380, 227 };
    SDL_FRect frame2 = { 610, 300, 380, 227 };
    SDL_FRect frame3 = { 1030, 300, 380, 227 };

    // ---------------- INNER BORDERS ----------------

    SDL_FRect border1 = { 200, 310, 360, 207 };
    SDL_FRect border2 = { 620, 310, 360, 207 };
    SDL_FRect border3 = { 1040, 310, 360, 207 };

    // ---------------- IMAGE POSITIONS ----------------

    SDL_FRect img1 = { 205, 315, 350, 197 };
    SDL_FRect img2 = { 625, 315, 350, 197 };
    SDL_FRect img3 = { 1045, 315, 350, 197 };

    bool running = true;
    SDL_Event event;

    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                running = false;

            if (event.type == SDL_EVENT_KEY_DOWN &&
                event.key.key == SDLK_ESCAPE)
                running = false;
        }

        // ---------------- BACKGROUND ----------------

        SDL_SetRenderDrawColor(renderer, 220, 220, 220, 255);
        SDL_RenderClear(renderer);

        // ---------------- SHADOWS ----------------

        SDL_SetRenderDrawColor(renderer, 120, 120, 120, 180);

        SDL_RenderFillRect(renderer, &shadow1);
        SDL_RenderFillRect(renderer, &shadow2);
        SDL_RenderFillRect(renderer, &shadow3);

        // ---------------- OUTER FRAMES ----------------

        SDL_SetRenderDrawColor(renderer, 101, 67, 33, 255);

        SDL_RenderFillRect(renderer, &frame1);
        SDL_RenderFillRect(renderer, &frame2);
        SDL_RenderFillRect(renderer, &frame3);

        // ---------------- INNER WHITE BORDERS ----------------

        SDL_SetRenderDrawColor(renderer, 245, 245, 245, 255);

        SDL_RenderFillRect(renderer, &border1);
        SDL_RenderFillRect(renderer, &border2);
        SDL_RenderFillRect(renderer, &border3);

        // ---------------- RENDER IMAGES ----------------

        SDL_RenderTexture(renderer, texture1, NULL, &img1);
        SDL_RenderTexture(renderer, texture2, NULL, &img2);
        SDL_RenderTexture(renderer, texture3, NULL, &img3);

        SDL_RenderPresent(renderer);
    }

    // ---------------- CLEANUP ----------------

    SDL_DestroyTexture(texture1);
    SDL_DestroyTexture(texture2);
    SDL_DestroyTexture(texture3);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();

    return 0;
}