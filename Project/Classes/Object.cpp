#include "Object.h"

Object::Object(float x, float y, sf::Vector2f size, std::string type) : x(x), y(y), type(std::move(type)) {
  obj.setPosition({x, y});
  obj.setSize(size);
}

void Object::ChangeColor(sf::Color color) { obj.setFillColor(color); }

void Object::drawTo(sf::RenderWindow& window) const { if (drawable) window.draw( obj ); };

bool Object::isDrawable() { return drawable; };

void Object::setDrawable(bool val) { drawable = val; }

std::string Object::getType() { return type; };

float Object::getX(){ return x; };
float Object::getY(){ return y; };

sf::RectangleShape& Object::getObj() { return obj; };

Block::Block(float x, float y, sf::Vector2f size, std::string type): Object(x, y, size, type) {
  ChangeColor(sf::Color::White);
}

Spike::Spike(float x, float y, sf::Vector2f size, std::string type) : Object(x, y, size, type) {
  ChangeColor(sf::Color::Red);
}

Orb::Orb(float x, float y, sf::Vector2f size, std::string type) : Object(x, y, size, type) {
  ChangeColor(sf::Color::Cyan);
}

Portal::Portal(float x, float y, sf::Vector2f size, std::string type) : Object(x, y, size, type) {
  ChangeColor(sf::Color::Blue);
}
