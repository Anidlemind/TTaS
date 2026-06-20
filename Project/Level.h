#include <SFML/Graphics.hpp>
#include "Factory/CharacterFactory.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <ctime>
#include <cmath>
#include <iostream>

class Level {
 private:
  int level_id;
  std::vector<std::shared_ptr<Object>> objects;
  std::shared_ptr<Character> character;

 public:
  Level(int level_id);

  void readLevel(const std::string& level_name);

  std::vector<std::shared_ptr<Object>>& getLevelObjects();

  int Play(sf::RenderWindow&);
};