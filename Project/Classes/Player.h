#include <SFML/Graphics.hpp>
#include "../Factory/ObjectFactories.h"
#include <memory>

class Character {
 protected:
  sf::RectangleShape player;
  sf::Texture texture;
  sf::Sprite sprite;
  clock_t jump_tick = 0, hit_tick = 0;
  float x_cords, y_cords, x_speed = 8, y_speed = 4, x_vector = 0, y_vector = 0, y_vel = 0.5;
  float jump_speed = -12, jump_cooldown = 6000, invincibility_duration = 10000;
  int hp = 1, jump_amount = 1;
  bool can_jump = true, in_air = true, invincible = false, drawable = true;

 public:

  Character(sf::Vector2f pos, sf::Vector2f size) {
    x_cords = pos.x, y_cords = pos.y;
    player.setPosition(pos);
    player.setSize(size);
    player.setFillColor(sf::Color::Green);
  }

  void SetSprite() {
    texture.loadFromFile("../Sprites/sprite.png");
    sprite.setTexture(texture);
    sprite.scale(4.1, 4.1);
  }

  sf::RectangleShape& getPlayer() { return player; };

  void changeDrawable(bool val) { drawable = val; };

  std::pair<float, float> getCords() { return {x_cords, y_cords}; };

  void setCords(float x, float y) { x_cords = x, y_cords = y; };

  int getHp() { return hp; };

  void reset() {
    jump_tick = 0, hit_tick = 0;
    x_cords, y_cords, x_speed = 8, y_speed = 4, x_vector = 0, y_vector = 0, y_vel = 0.5;
    jump_speed = -12, jump_cooldown = 12000, invincibility_duration = 20000;
    hp = 1, jump_amount = 1;
    can_jump = true, in_air = true, invincible = false, drawable = true;
  }

  void updateRect() {
    player.setPosition({x_cords, y_cords});
    sprite.setPosition({x_cords, y_cords});
  }

  void drawTo(sf::RenderWindow& window) const {
    window.draw(player);
    window.draw(sprite);
  }

  void setPos(sf::Vector2f pos) { player.setPosition(pos); }

  void fall() {
    if (in_air) {
      y_cords += y_speed;
      updateRect();
    }
  }

  void increaseFallSpeed() {
    in_air = true;
    y_speed += y_vel;
  }

  void jump() {
    if (jump_amount > 0) {
      if (can_jump) {
        jump_amount -= 1;
        y_speed = jump_speed;
        jump_tick = clock();
        can_jump = false;
      } else {
        auto tick = clock();

        if (tick - jump_tick >= jump_cooldown || !sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
          can_jump = true;
      }
    }
  }

  bool move_by_x(std::vector<std::shared_ptr<Object>>& objects) {
    auto curr_x = x_cords, curr_y = y_cords;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
      x_cords -= x_speed;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
      x_cords += x_speed;
    }

    updateRect();

    for (const auto& object : objects) {
      if (object->getType() != "block") {
        continue;
      }
      if (player.getGlobalBounds().intersects(object->getObj().getGlobalBounds())) {
        if (curr_x >= object->getX() + object->getObj().getSize().x) {
          x_cords = object->getX() + object->getObj().getSize().x;
        } else if (curr_x <= object->getX()) {
          x_cords = object->getX() - player.getSize().x;
        }
        y_cords = curr_y;

        x_vector = 0;
        updateRect();
        return false;
      }
    }

    updateRect();

    x_vector = x_cords - curr_x;
    return true;
  }

  void move_by_y(std::vector<std::shared_ptr<Object>>& objects) {
    auto curr_y = y_cords;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
      jump();
    }
    fall();

    bool flag = false;
    for (const auto& object : objects) {
      if (object->getType() != "block")
        continue;
      if (player.getGlobalBounds().intersects(object->getObj().getGlobalBounds())) {
        flag = true;
        if (curr_y < object->getY()) {
          y_cords = object->getY() - player.getSize().y;
          jump_amount = 1;
        } else {
          y_cords = object->getY() + object->getObj().getSize().y;
        }

        y_speed = 0;
        in_air = false;
        y_vector = 0;
        updateRect();
        break;
      }
    }

    if (flag) {
      return;
    }

    if (y_speed != 0) {
      y_vector = y_cords - curr_y;
    } else {
      y_vector = 0;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
      increaseFallSpeed();
    }

    increaseFallSpeed();
  }

  void update_hp() {
    if (!invincible) {
      --hp;
      invincible = true;
      hit_tick = clock();
    } else {
      auto tick = clock();
      invincible = tick - hit_tick < invincibility_duration;
    }
  }

  void orb_collision(std::shared_ptr<Object>& orb) {
    if (player.getGlobalBounds().intersects(orb->getObj().getGlobalBounds())) {
      if (orb->isDrawable()) {
        ++jump_amount;
        orb->setDrawable(false);
      }
    }
  }

  void spike_collision(const std::shared_ptr<Object>& spike) {
    if (player.getGlobalBounds().intersects(spike->getObj().getGlobalBounds()))
      update_hp();
  }

  bool end_collision(const std::shared_ptr<Object>& end) {
    if (player.getGlobalBounds().intersects(end->getObj().getGlobalBounds()))
      return true;
    return false;
  }

  bool screen_collision(const sf::RenderWindow& window) {
    auto sz = window.getSize();
    return (x_cords < 0 || x_cords + player.getSize().x > sz.x || y_cords < 0 || y_cords + player.getSize().y > sz.y);
  }

  bool getDrawable() { return drawable; };
};

class HealthyCharacter : public Character {
 public:
  HealthyCharacter(sf::Vector2f pos,
                   sf::Vector2f size)
      : Character(pos,size) {}
};

class SpeedyCharacter : public Character {
 public:
  SpeedyCharacter(sf::Vector2f pos,
                   sf::Vector2f size)
      : Character(pos,size) {}
};

class GravityCharacter : public Character {
 public:
  GravityCharacter(sf::Vector2f pos,
                   sf::Vector2f size)
      : Character(pos,size) {}
};


class InvincibleCharacter : public Character {
 public:
  InvincibleCharacter(sf::Vector2f pos,
                   sf::Vector2f size)
      : Character(pos,size) {}
};