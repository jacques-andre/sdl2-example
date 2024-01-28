#include <SDL.h>
#include <SDL_ttf.h>
#include <stdio.h>

//Screen dimension constants
const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;

int main( int argc, char* args[] ) {
	//The window we'll be rendering to
	SDL_Window* window = NULL;
	TTF_Font* Font = NULL;

	//The surface contained by the window
	SDL_Surface* screenSurface = NULL;

	//Initialize SDL
	if( SDL_Init( SDL_INIT_VIDEO ) < 0 ) {
		printf( "SDL could not initialize! SDL_Error: %s\n", SDL_GetError() );
	}
	if (TTF_Init() < 0) {
		printf("Error from TTF_Init: %s \n", TTF_GetError());
	}
	else {
		//Create window
		Font = TTF_OpenFont("/Users/jacques/dev/sdl2-example/src/example.ttf", 50);
		if (!Font) {
			printf("Failed to load font: %s \n", TTF_GetError());
		}
		SDL_Color Color = {33, 110, 18};
		SDL_Surface* TextSurface {
			TTF_RenderUTF8_Blended(Font, "Hello World!", Color)
		};
		if (!TextSurface) {
			printf("failed to get text surface %s \n", TTF_GetError());
		}


		window = SDL_CreateWindow( "fun", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, (SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE ));
		if( window == NULL ) {
			printf( "Window could not be created! SDL_Error: %s\n", SDL_GetError() );
		}
		else {
			//Get window surface
			screenSurface = SDL_GetWindowSurface( window );
			//Fill the surface white
			SDL_FillRect( screenSurface, NULL, SDL_MapRGB( screenSurface->format, 27, 25, 24 ) );
			SDL_BlitSurface(TextSurface, nullptr, SDL_GetWindowSurface(window), nullptr);
			//Update the surface
			SDL_UpdateWindowSurface( window );
			printf("runnning boi.... \n");
            //Hack to get window to stay up
            SDL_Event e; bool quit = false; while( quit == false ){ while( SDL_PollEvent( &e ) ){ if( e.type == SDL_QUIT ) quit = true; } }
		}
	}
	//Destroy window
	SDL_DestroyWindow( window );
	//Quit SDL subsystems
	SDL_Quit();
	TTF_CloseFont(Font);
	TTF_Quit();
	return 0;
}

