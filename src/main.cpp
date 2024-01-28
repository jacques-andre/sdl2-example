#include "app.h"

int main(int argc, char *args[]) {
	App* app = new App();
	app->render();
    app->eventLoop();
}
