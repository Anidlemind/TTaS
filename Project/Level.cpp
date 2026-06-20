#include "Level.h"

void Level::readLevel(const std::string& level_name) {

  std::shared_ptr<ObjectCreator> blockC = std::make_shared<BlockCreator>();
  std::shared_ptr<ObjectCreator> orbC = std::make_shared<OrbCreator>();
  std::shared_ptr<ObjectCreator> spikeC = std::make_shared<SpikeCreator>();
  std::shared_ptr<ObjectCreator> portalC = std::make_shared<PortalCreator>();
  std::shared_ptr<CharacterFactory> playerC = std::make_shared<HealthyCharacterCreator>();

  auto looking_for = "../MapBuilder/maps/" + level_name + ".txt";
  std::ifstream file(looking_for);
  std::string line;
  sf::Vector2f start_pos, end_pos;
  std::shared_ptr<Object> shared;
  std::shared_ptr<Character> sharedPlayer;
  while (std::getline(file, line)) {
    std::istringstream iss(line);
    float pos_x, pos_y;
    char type;
    if (!(iss >> pos_x >> pos_y >> type)) {
      std::cerr << "Not valid level data, you've f***ed up\n";
      file.close();
      throw;
    } else {
      if (type == 'b') {
        shared = (blockC->create(pos_x, pos_y, "block"));
        objects.push_back(std::move(shared));
      }
      if (type == 'o') {
        shared = (orbC->create(pos_x, pos_y, "orb"));
        objects.push_back(std::move(shared));
      }
      if (type == 's') {
        shared = (spikeC->create(pos_x, pos_y, "spike"));
        objects.push_back(std::move(shared));
      }
      if (type == 'e') {
        shared = (portalC->create(pos_x, pos_y, "end"));
        objects.push_back(std::move(shared));
      }
      if (type == 'p') {
        sharedPlayer = (playerC->createCharacter({pos_x, pos_y}));
        sharedPlayer->SetSprite();
        character = (std::move(sharedPlayer));
      }
    }
  }
  file.close();
}

Level::Level(int level_id) : level_id(level_id) { readLevel("../MapBuilder/maps/lvl" + std::to_string(level_id) + ".txt"); }

std::vector<std::shared_ptr<Object>>& Level::getLevelObjects() { return objects; }

int Level::Play(sf::RenderWindow& window) {

  window.clear();

  sf::Font font;
  font.loadFromFile("../Levitation.otf");

//  sf::RenderWindow menu(sf::VideoMode(1900, 900), "Menu");
//  menu.setMouseCursorVisible(true);
//  sf::RectangleShape backGround(sf::Vector2f(1900, 900));
//  sf::Texture bg;
//  bg.loadFromFile("../Sprites/cybercity.jpg");
//  backGround.setTexture(&bg);
//
//  sf::Text Title;
//  Title.setFont(font);
//  InitText(Title, 40, 50, "Through Time And Space", 150, sf::Color::Magenta, 3, sf::Color::Black);
//
//  sf::String buttons[]{L"Play", L"Cringe"};
//
//  game::GameMenu mymenu(menu, 950, 350, 2, buttons, 100, 120);
//  mymenu.setColorTextMenu(sf::Color(237, 147, 0), sf::Color::Red, sf::Color::Black);
//  mymenu.AlignMenu(2);
//
//  while (menu.isOpen())
//  {
//    sf::Event event;
//    while (menu.pollEvent(event))
//    {
//      if (event.type == sf::Event::KeyReleased)
//      {
//        // События выбра пунктов меню
//        // нажати на клавиатуре стрелки вверх
//        if (event.key.code == sf::Keyboard::Up) { mymenu.MoveUp(); }
//        // нажати на клавиатуре стрелки вниз
//        if (event.key.code == sf::Keyboard::Down) { mymenu.MoveDown(); }
//        // нажати на клавиатуре клавиши Enter
//        if (event.key.code == sf::Keyboard::Space)
//        {
//          // Переходим на выбранный пункт меню
//          if (mymenu.getSelectedMenuNumber() != 1000)
//          {
//            menu.close();
//          }
//        }
//      }
//    }
//
//    menu.clear();
//    menu.draw(backGround);
//    menu.draw(Title);
//    mymenu.draw();
//    menu.display();
//  }

  window.setFramerateLimit(60);

  readLevel("lvl1");

  std::shared_ptr<Object> end;

  std::pair<float, float> start = character->getCords();

  for (auto i : objects) {
    if (i->getType() == "end") {
      end = i;
    }
  }

  bool stop = false;
  sf::Clock clock;
  sf::Time timer = clock.getElapsedTime();
  sf::Time timer1 = clock.getElapsedTime();
  long long elapsed = 0;

  while (window.isOpen()) {
    if (!stop)
      timer1 = clock.getElapsedTime();
    elapsed = (timer1 - timer).asMilliseconds();
    std::string time = std::to_string((elapsed / 1000) / 60);
    time += ":";
    time += std::to_string(elapsed / 1000 % 60);
    time += ":";
    time += std::to_string(elapsed % 1000 / 10);

    sf::Text text;
    text.setFont(font);
    text.setString(time);
    text.setFillColor(sf::Color::Red);

    if (character->getDrawable()) {
      character->move_by_x(objects);
      character->move_by_y(objects);
    }

    for (auto object : objects) {
      if (object->getType() == "orb")
        character->orb_collision(object);
    }
    character->updateRect();

    sf::Event event{};
    while (window.pollEvent(event)) {
      switch (event.type) {
        case sf::Event::Closed:
          window.close();
          return -1;
      }
    }

    window.clear();
    for (const auto& object : objects) {
      if (object->isDrawable())
        object->drawTo(window);
    }

    if (character->getDrawable())
      character->drawTo(window);

    for (const auto& spike : objects) {
      if (spike->getType() == "spike") {
        character->spike_collision(spike);
        if (spike->isDrawable())
          spike->drawTo(window);
      }
    }

    for (const auto& orb : objects) {
      if (orb->getType() == "orb" && orb->isDrawable())
        orb->drawTo(window);
    }

    if (character->getPlayer().getGlobalBounds().intersects(end->getObj().getGlobalBounds())) {
      stop = true;
      character->changeDrawable(false);
      end->setDrawable(false);
      std::string level("../MapBuilder/Best_Results/lvl1.txt");
      std::ifstream result;
      result.open(level);
      long long res = 1e18;
      std::string prev_res;
      std::getline(result, prev_res);
      if (prev_res.length() != 0) {
        std::istringstream iss(prev_res);
        iss >> res;
      }
      result.close();
      std::ofstream update(level);
      res = std::min(res, elapsed);
      update.clear();
      update << std::to_string(res);
      result.close();
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::R) || character->getHp() <= 0 || character->screen_collision(window)) {
      character->reset();
      end->setDrawable(true);
      character->setCords(start.first, start.second);
      timer = timer1;
      stop = false;
      for (auto& i : objects) {
        i->setDrawable(true);
      }
    }

    if (!stop) {
      text.setPosition({0, 0});
      window.draw(text);
    } else {
      text.setPosition({ window.getSize().x / 2.0f, 725});
      sf::Text roast;
      sf::Text rank;
      rank.setFont(font);
      roast.setFont(font);
      roast.setPosition({window.getSize().x / 2.0f, 775});
      rank.setPosition({ window.getSize().x / 2.0f, 825});
      if (elapsed / 1000 >= 8) {
        rank.setFillColor(sf::Color::Red);
        text.setFillColor(sf::Color::Red);
        roast.setFillColor(sf::Color::Red);
        rank.setString("D");
        roast.setString("Are you even trying?");
      } else if (elapsed / 1000 >= 6) {
        rank.setFillColor(sf::Color::Yellow);
        text.setFillColor(sf::Color::Yellow);
        roast.setFillColor(sf::Color::Yellow);
        rank.setString("C");
        roast.setString("Could be better...");
      } else if (elapsed / 1000 >= 4) {
        rank.setFillColor(sf::Color::Green);
        text.setFillColor(sf::Color::Green);
        roast.setFillColor(sf::Color::Green);
        rank.setString("B");
        roast.setString("It's ok");
      } else if (elapsed / 100 >= 32) {
        rank.setFillColor(sf::Color::Cyan);
        text.setFillColor(sf::Color::Cyan);
        roast.setFillColor(sf::Color::Cyan);
        rank.setString("A");
        roast.setString("Good enough");
      } else {
        rank.setFillColor(sf::Color::Magenta);
        text.setFillColor(sf::Color::Magenta);
        roast.setFillColor(sf::Color::Magenta);
        rank.setString("S");
        roast.setString("Perfect!");
      }

      window.draw(text);
      window.draw(rank);
      window.draw(roast);
    }

    window.display();
  };
  return -1;
  // return next_level_id;
}