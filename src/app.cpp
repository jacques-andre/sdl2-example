#include "app.h"

const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;
const char* WINDOW_NAME = "fun";

App::App() {
    // init SDL
    if (SDL_Init(SDL_INIT_EVERYTHING) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
    }
    // Create window
    m_pWindow = SDL_CreateWindow(
        WINDOW_NAME, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
        SCREEN_WIDTH, SCREEN_HEIGHT, (SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE));
    // null check
    if (m_pWindow == nullptr) {
        printf("failed to init window %s \n", SDL_GetError());
    }
    m_pRenderer = SDL_CreateRenderer(m_pWindow, -1, SDL_RENDERER_ACCELERATED);
    if (m_pRenderer == nullptr) {
        printf("failed to init renderer %s \n", SDL_GetError());
    }
    SDL_GetWindowSizeInPixels(m_pWindow, &m_pWidth, &m_pHeight);
    m_pIsRunning = true;
}

void App::render() {
    // draw boxes
    draw();
    SDL_RenderPresent(m_pRenderer);
}

void App::eventLoop() {
    SDL_Event event;
    while (m_pIsRunning) {
        // main window events
        while (SDL_PollEvent(&event)) {
            // quit
            if (event.type == SDL_QUIT) {
                App::~App();
            }
            // window resized
            if (event.type == SDL_WINDOWEVENT &&
                event.window.event == SDL_WINDOWEVENT_RESIZED) {
                SDL_GetWindowSizeInPixels(m_pWindow, &m_pWidth, &m_pHeight);
                printf("window has been resized! w: %d h: %d \n", m_pWidth, m_pHeight);
                render();
            }
        }
    }
}

void App::draw() {
    SDL_SetRenderDrawColor(m_pRenderer, 0xFF,0x00,0x00,0xFF);
    // Get window surface
    SDL_Rect box;
    for (int i = 0; i <= 200; i++) {
        int xStart = 0;
        int xEnd = m_pWidth;
        int yStart = 10 + (i*10);
        int yEnd = (i+1) * 10;
        SDL_RenderDrawLine(m_pRenderer, xStart, yStart, xEnd, yEnd);
        SDL_SetRenderDrawBlendMode(m_pRenderer, SDL_BLENDMODE_ADD);
    }
}

App::~App() {
    printf("quitting! \n");
    m_pIsRunning = false;
    SDL_DestroyWindow(m_pWindow);
    SDL_Quit();
}