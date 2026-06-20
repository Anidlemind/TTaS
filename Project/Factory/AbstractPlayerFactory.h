#include <SFML/Graphics.hpp>
#include "../Classes/Player.h"
#include <memory>

class CharacterFactory {
 public:
  virtual std::shared_ptr<Character> createCharacter(sf::Vector2f position) = 0;
};