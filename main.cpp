#include <SFML/Graphics.hpp>

#include "src/TileMap.hpp"

#include <cmath>
#include <filesystem>

int main()
{
    sf::RenderWindow window(sf::VideoMode(960, 640), "PixMH");
    window.setFramerateLimit(60);

    const std::filesystem::path sourceDir(PIXMH_SOURCE_DIR);
    TileMap map;
    if (!map.load((sourceDir / "assets/maps/mapTest1.tmx").string()))
        return 1;

    sf::Texture playerTexture;
    if (!playerTexture.loadFromFile((sourceDir / "assets/player.png").string()))
        return 1;

    sf::Sprite player(playerTexture);
    player.setPosition(240.f, 160.f);
    player.setScale(2.f, 2.f);

    sf::Clock clock;
    while (window.isOpen())
    {
        const float dt = clock.restart().asSeconds();

        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
                window.close();
        }

        const float speed = 120.f;
        sf::Vector2f direction;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Z) || sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
            direction.y -= 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
            direction.y += 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Q) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
            direction.x -= 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
            direction.x += 1.f;

        if (direction.x != 0.f || direction.y != 0.f)
        {
            const float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
            player.move(direction / length * speed * dt);
        }

        window.clear(sf::Color::Black);
        window.draw(map);
        window.draw(player);
        window.display();
    }
}
