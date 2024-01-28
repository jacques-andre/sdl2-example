#include "app.h"
#include "SDL_ttf.h"

const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;
const char* WINDOW_NAME = "fun";

App::App() {
    // init SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
    }
    // Create window
    m_pWindow = SDL_CreateWindow(
        WINDOW_NAME, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
        SCREEN_WIDTH, SCREEN_HEIGHT, (SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE));
    // null check
    if (m_pWindow == NULL) {
        printf("failed to init window %s \n", SDL_GetError());
    }
    m_pIsRunning = true;
}

void App::render() {
    // Get window surface
    SDL_Surface* screenSurface = SDL_GetWindowSurface(m_pWindow);
    // Fill the surface white
    SDL_FillRect(screenSurface, NULL,
                 SDL_MapRGB(screenSurface->format, 27, 25, 24));
    // SDL_BlitSurface(TextSurface, nullptr, SDL_GetWindowSurface(window),
    //                 nullptr);
    SDL_UpdateWindowSurface(m_pWindow);
}

void App::eventLoop() {
    SDL_Event event;
    while (m_pIsRunning) {
        // main window events
        while (SDL_PollEvent(&event)) {
            // quit
            if (event.type == SDL_QUIT) {
                App::~App();
                break;
            }
            // window resized
            if (event.type == SDL_WINDOWEVENT &&
                event.window.event == SDL_WINDOWEVENT_RESIZED) {
                int w, h = 0;
                SDL_GetWindowSizeInPixels(m_pWindow, &w, &h);
                printf("window has been resized! w: %d h: %d \n", w, h);
            }
        }
    }
}

App::~App() {
    printf("quitting! \n");
    m_pIsRunning = false;
    SDL_DestroyWindow(m_pWindow);
    SDL_Quit();
}