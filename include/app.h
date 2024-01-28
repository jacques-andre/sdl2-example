#include "SDL.h"

#ifndef APP_H
#define APP_H

class App {
    private:
        bool m_pIsRunning;
        SDL_Window* m_pWindow;
        SDL_Renderer* m_pRenderer;

    public:
        App();
        ~App();
        void render();
        void eventLoop();
};

#endif // APP_H
