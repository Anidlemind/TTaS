#include "Game.h"

Game::Game() { window.create(sf::VideoMode(1900, 900), "window"); }

void Game::LevelPlay(Level lvl) { lvl.Play(window); }

void Game::Init() {
  std::vector<cScreen*> Screens;
  MainMenu MM;
  Screens.push_back(&MM);
  int screen = 0;
  while (screen >= 0) {
    if (screen == 1) {
      Level lvl(screen);
      screen = lvl.Play(window);
    } else {
      screen = Screens[screen]->Run(window);
    }
  }
}
