#pragma once

#include <SFML/Graphics.hpp>

#include <string>
#include <vector>

class TileMap : public sf::Drawable
{
public:
    bool load(const std::string& mapPath);  //charge la map
    sf::Vector2u getMapSize() const;

private:
    struct Layer  // les différentes couches dans tiled
    {
        std::string name;
        std::vector<unsigned int> tiles;
    };

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    sf::Texture tilesetTexture;
    sf::Vector2u tileSize;
    sf::Vector2u mapSize;
    unsigned int tilesetColumns = 0;
    unsigned int firstGid = 1;
    std::vector<Layer> layers;
};
