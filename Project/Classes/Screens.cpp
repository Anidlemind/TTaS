#include "Screens.h"
#include "../GameMenu.h"

void InitText(sf::Text& mtext, float xpos, float ypos, std::string str, int size_font,
              sf::Color menu_text_color, int bord, sf::Color border_color) {
  mtext.setCharacterSize(size_font);
  mtext.setPosition(xpos, ypos);
  mtext.setString(str);
  mtext.setFillColor(menu_text_color);
  mtext.setOutlineThickness(bord);
  mtext.setOutlineColor(border_color);
}


int MainMenu::Run(sf::RenderWindow& window) {
    sf::Font font;
    font.loadFromFile("../Levitation.otf");

    window.setMouseCursorVisible(true);

    sf::RectangleShape backGround(sf::Vector2f(1900, 900));
    sf::Texture bg;
    bg.loadFromFile("../Sprites/cybercity.jpg");
    backGround.setTexture(&bg);

    sf::Text Title;
    Title.setFont(font);
    InitText(Title, 40, 50, "Through Time And Space", 150, sf::Color::Magenta, 3, sf::Color::Black);

    sf::String buttons[]{L"Play", L"Cringe"};

    game::GameMenu mymenu(window, 950, 350, 2, buttons, 100, 120);
    mymenu.setColorTextMenu(sf::Color(237, 147, 0), sf::Color::Red, sf::Color::Black);
    mymenu.AlignMenu(2);

    while (window.isOpen())
    {
      sf::Event event;
      while (window.pollEvent(event))
      {
        if (event.type == sf::Event::Closed) {
          return -1;
        }
        if (event.type == sf::Event::KeyReleased)
        {
          // События выбра пунктов меню
          // нажати на клавиатуре стрелки вверх
          if (event.key.code == sf::Keyboard::Up) { mymenu.MoveUp(); }
          // нажати на клавиатуре стрелки вниз
          if (event.key.code == sf::Keyboard::Down) { mymenu.MoveDown(); }
          // нажати на клавиатуре клавиши Space
          if (event.key.code == sf::Keyboard::Space)
          {
            window.clear();
            return 1;
          }
        }
      }

      window.clear();
      window.draw(backGround);
      window.draw(Title);
      mymenu.draw();
      window.display();
    }
    return -1;
}