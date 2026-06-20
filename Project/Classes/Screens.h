#include <SFML/Graphics.hpp>

class cScreen {
 public:
  virtual int Run(sf::RenderWindow& window) = 0;
};

class MainMenu : public cScreen {
 public:
  MainMenu(void) {};

  int Run(sf::RenderWindow& window) override;
};