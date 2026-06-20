#include "AbstractPlayerFactory.h"

class HealthyCharacterCreator : public CharacterFactory {
  std::shared_ptr<Character> createCharacter(sf::Vector2f position) override {
    HealthyCharacter player(position, {25, 25});
    return std::make_shared<HealthyCharacter>(player);
  }
};

class SpeedyCharacterCreator : public CharacterFactory {
  std::shared_ptr<Character> createCharacter(sf::Vector2f position) override {
    SpeedyCharacter player(position, {25, 25});
    return std::make_shared<SpeedyCharacter>(player);
  }
};

class GravityCharacterCreator : public CharacterFactory {
  std::shared_ptr<Character> createCharacter(sf::Vector2f position) override {
    GravityCharacter player(position, {25, 25});
    return std::make_shared<GravityCharacter>(player);
  }
};

class InvincibleCharacterCreator : public CharacterFactory {
  std::shared_ptr<Character> createCharacter(sf::Vector2f position) override {
    InvincibleCharacter player(position, {25, 25});
    return std::make_shared<InvincibleCharacter>(player);
  }
};