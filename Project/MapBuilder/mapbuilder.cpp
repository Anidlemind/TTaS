#include <iostream>
#include <fstream>
#include <SFML/Graphics.hpp>

struct Chars {
  float x, y;
  char type;
};

class Button {
public:
  Button (sf::Vector2f, sf::Vector2f, char type);
  void checkClick (const sf::Vector2i&, char&);
  char getType();
  void drawTo(sf::RenderWindow&);
private:
  sf::RectangleShape button;
  char type{};
};

Button::Button(sf::Vector2f location, sf::Vector2f size, char type) : type(type) {
  button.setSize(size);
  button.setPosition(location);
  if (type == 'b')
    button.setFillColor(sf::Color::White);
  if (type == 'o')
    button.setFillColor(sf::Color::Cyan);
  if (type == 's')
    button.setFillColor(sf::Color::Red);
  if (type == 'p')
    button.setFillColor(sf::Color::Green);
  if (type == 'e')
    button.setFillColor(sf::Color::Blue);
}

void Button::drawTo(sf::RenderWindow& window) { window.draw(button); }

char Button::getType() { return type; }

void Button::checkClick (const sf::Vector2i& mousePos, char& curr_type) {
  if (mousePos.x>button.getPosition().x && mousePos.x<(button.getPosition().x + button.getSize().x)) {
    if(mousePos.y>button.getPosition().y && mousePos.y<(button.getPosition().y + button.getSize().y)) {
      curr_type = type;
    }
  }
}

int main() {

  std::string level_name;
  std::cin >> level_name;
  level_name += ".txt";
  level_name = "../MapBuilder/maps/" + level_name;

  char curr_type = 'b';

  sf::RenderWindow window(sf::VideoMode(1900, 900), "Window");

  window.setKeyRepeatEnabled(false);

  std::vector<std::string> object_types = {"block", "player", "orb", "end"};

  Button button_block(sf::Vector2f{100, 800}, sf::Vector2f {50, 50}, 'b');
  Button button_player(sf::Vector2f{200, 800}, sf::Vector2f {50, 50}, 'p');
  Button button_orb(sf::Vector2f{300, 800}, sf::Vector2f {50, 50}, 'o');
  Button button_end(sf::Vector2f{400, 800}, sf::Vector2f {50, 50}, 'e');
  Button button_spike(sf::Vector2f{500, 800}, sf::Vector2f{50, 50}, 's');

  std::vector<Chars> objects;

  while (window.isOpen()) {

    sf::Event event{};
    while (window.pollEvent(event)) {
      switch (event.type) {
      case sf::Event::Closed:
        window.close();
      }
    }

    if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
      auto mousePos = sf::Mouse::getPosition(window);
      button_player.checkClick(mousePos, curr_type);
      button_orb.checkClick(mousePos, curr_type);
      button_block.checkClick(mousePos, curr_type);
      button_end.checkClick(mousePos, curr_type);
      button_spike.checkClick(mousePos, curr_type);
      if (sf::Mouse::getPosition(window).y <= 700) {
        mousePos.x -= mousePos.x % 25;
        mousePos.y -= mousePos.y % 25;
        bool flag = true;
        for (auto &obj : objects)
          if (obj.x == mousePos.x && obj.y == mousePos.y) {
            flag = false;
            break;
          }
        if (flag) {
          objects.push_back({static_cast<float>(mousePos.x),
                             static_cast<float>(mousePos.y), curr_type});
          std::cerr << "Object Spawned\n";
        }
      }
    } else if (sf::Mouse::isButtonPressed(sf::Mouse::Right)) {
      auto mousePos = sf::Mouse::getPosition(window);
      mousePos.x -= mousePos.x % 25;
      mousePos.y -= mousePos.y % 25;
      for (auto& obj : objects)
        if (obj.x == mousePos.x && obj.y == mousePos.y)
          std::swap(obj, objects[objects.size() - 1]), objects.pop_back();
    }

    window.clear();
    for (auto& obj : objects) {
      sf::RectangleShape object({25, 25});
      object.setPosition({obj.x, obj.y});
      if (obj.type == 'b') { object.setFillColor(sf::Color::White); };
      if (obj.type == 'p') { object.setFillColor(sf::Color::Green); };
      if (obj.type == 'e') { object.setFillColor(sf::Color::Blue); };
      if (obj.type == 'o') { object.setFillColor(sf::Color::Cyan); };
      if (obj.type == 's') { object.setFillColor(sf::Color::Red); };
      window.draw(object);
    }
    button_block.drawTo(window);
    button_player.drawTo(window);
    button_orb.drawTo(window);
    button_end.drawTo(window);
    button_spike.drawTo(window);
    window.display();
  }

  std::ofstream file(level_name);

  if (!file.is_open()) {
    std::cerr << "cringe";
  }

  for (auto i : objects) {
    file << i.x << ' ' << i.y << ' ' << i.type << '\n';
  }

  file.close();
}