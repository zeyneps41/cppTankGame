#include "Game.h"

int main() {
    srand(static_cast<unsigned>(time(nullptr)));
    Game::getInstance()->run();
    return 0;
}