#include "../Level.h"
#include "Screens.h"

class Game {
 private:
  sf::RenderWindow window;

 public:
  Game();
  void LevelPlay(Level);
  void Init();
};