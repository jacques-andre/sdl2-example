#include "SDL.h"

#ifndef APP_H
#define APP_H

class App {
    private:
        bool m_pIsRunning;
        SDL_Window* m_pWindow;
        SDL_Renderer* m_pRenderer;
        int m_pWidth;
        int m_pHeight;

    public:
        App();
        ~App();
        void render();
        void eventLoop();
        void draw();
};

#endif // APP_H
