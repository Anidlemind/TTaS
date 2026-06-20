#include <SFML/Graphics.hpp>

class Object {
 protected:
  float x, y;
  bool drawable = true;
  std::string type;
  sf::RectangleShape obj;

 public:
  Object(float x, float y, sf::Vector2f size, std::string type = "obj");
  void ChangeColor(sf::Color color);
  void drawTo(sf::RenderWindow& window) const;
  std::string getType();
  float getX();
  float getY();
  sf::RectangleShape& getObj();
  bool isDrawable();
  void setDrawable(bool);
};

class Block : public Object {
 public:
  Block(float x, float y, sf::Vector2f size, std::string type);
};

class Spike : public Object {
 public:
  Spike(float x, float y, sf::Vector2f size, std::string type);
};

class Orb : public Object {
 private:
 public:
  Orb(float x, float y, sf::Vector2f size, std::string type);
};

class Portal : public Object {
 public:
  Portal(float x, float y, sf::Vector2f size, std::string type);
};
