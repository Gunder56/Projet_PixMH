#include "TileMap.hpp"

#include <filesystem>
#include <fstream>
#include <regex>
#include <sstream>

namespace
{
    bool readFile(const std::filesystem::path& path, std::string& content)
    {
        std::ifstream file(path);
        if (!file)
            return false;

        std::ostringstream stream;
        stream << file.rdbuf();
        content = stream.str();
        return true;
    }

    std::string attribute(const std::string& text, const std::string& name) // récupère les valeurs de l'attribut demander
    {
        const std::regex pattern(name + R"REGEX(="([^"]*)")REGEX");
        std::smatch match;
        if (std::regex_search(text, match, pattern))
            return match[1].str();
        return {};
    }

    unsigned int toUnsigned(const std::string& value, unsigned int fallback = 0)
    {
        try
        {
            return value.empty() ? fallback : static_cast<unsigned int>(std::stoul(value));
        }
        catch (const std::exception&)
        {
            return fallback;
        }
    }

    std::vector<unsigned int> parseCsv(const std::string& csv)
    {
        std::vector<unsigned int> values;
        std::stringstream stream(csv);
        std::string value;

        while (std::getline(stream, value, ','))
        {
            try
            {
                values.push_back(value.empty() ? 0u : static_cast<unsigned int>(std::stoul(value)));
            }
            catch (const std::exception&)
            {
                values.push_back(0);
            }
        }
        return values;
    }
}

bool TileMap::load(const std::string& mapPath)
{
    std::string mapContent;
    const std::filesystem::path mapFile(mapPath);  // récupère le .tmx
    if (!readFile(mapFile, mapContent))
        return false;

    mapSize = {
        toUnsigned(attribute(mapContent, "width")),
        toUnsigned(attribute(mapContent, "height"))
    };
    tileSize = {
        toUnsigned(attribute(mapContent, "tilewidth")),
        toUnsigned(attribute(mapContent, "tileheight"))
    };

    const std::regex tilesetPattern(R"REGEX(<tileset[^>]*firstgid="([0-9]+)"[^>]*source="([^"]+)")REGEX");
    std::smatch tilesetMatch;
    if (!std::regex_search(mapContent, tilesetMatch, tilesetPattern))
        return false;

    firstGid = toUnsigned(tilesetMatch[1].str(), 1);

    const std::filesystem::path tilesetFile = mapFile.parent_path() / tilesetMatch[2].str();  // récupère le .tsx

    std::string tilesetContent;
    if (!readFile(tilesetFile, tilesetContent))
        return false;

    tileSize = {
        toUnsigned(attribute(tilesetContent, "tilewidth"), tileSize.x),
        toUnsigned(attribute(tilesetContent, "tileheight"), tileSize.y)
    };
    tilesetColumns = toUnsigned(attribute(tilesetContent, "columns"));

    const std::regex imagePattern(R"REGEX(<image[^>]*source="([^"]+)")REGEX");
    std::smatch imageMatch;
    if (!std::regex_search(tilesetContent, imageMatch, imagePattern))
        return false;

    const std::filesystem::path imageFile = tilesetFile.parent_path() / imageMatch[1].str();
    if (!tilesetTexture.loadFromFile(imageFile.string()))
        return false;

    if (tilesetColumns == 0 && tileSize.x != 0)
        tilesetColumns = tilesetTexture.getSize().x / tileSize.x;
    if (tilesetColumns == 0 || tileSize.x == 0 || tileSize.y == 0)
        return false;

    layers.clear();
    const std::regex layerPattern(R"REGEX(<layer[^>]*name="([^"]+)"[^>]*>[\s\S]*?<data[^>]*encoding="csv"[^>]*>([\s\S]*?)</data>[\s\S]*?</layer>)REGEX");
    for (std::sregex_iterator it(mapContent.begin(), mapContent.end(), layerPattern), end; it != end; ++it)
    {
        Layer layer;
        layer.name = (*it)[1].str();
        layer.tiles = parseCsv((*it)[2].str());
        if (layer.tiles.size() < mapSize.x * mapSize.y)
            layer.tiles.resize(mapSize.x * mapSize.y, 0);
        layers.push_back(std::move(layer));
    }

    return !layers.empty();
}

sf::Vector2u TileMap::getMapSize() const
{
    return mapSize;
}

void TileMap::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    sf::VertexArray vertices(sf::Quads, mapSize.x * mapSize.y * 4);

    for (const Layer& layer : layers)
    {
        for (unsigned int y = 0; y < mapSize.y; ++y)
        {
            for (unsigned int x = 0; x < mapSize.x; ++x)
            {
                const std::size_t index = y * mapSize.x + x;
                const unsigned int gid = layer.tiles[index];
                const std::size_t vertexIndex = index * 4;
                sf::Vertex* quad = &vertices[vertexIndex];
                if (gid < firstGid)
                {
                    for (int vertex = 0; vertex < 4; ++vertex)
                        quad[vertex].color.a = 0;
                    continue;
                }

                const unsigned int localId = gid - firstGid;
                const unsigned int tileX = localId % tilesetColumns;
                const unsigned int tileY = localId / tilesetColumns;
                for (int vertex = 0; vertex < 4; ++vertex)
                    quad[vertex].color = sf::Color::White;
                quad[0].position = {x * static_cast<float>(tileSize.x), y * static_cast<float>(tileSize.y)};
                quad[1].position = {(x + 1) * static_cast<float>(tileSize.x), y * static_cast<float>(tileSize.y)};
                quad[2].position = {(x + 1) * static_cast<float>(tileSize.x), (y + 1) * static_cast<float>(tileSize.y)};
                quad[3].position = {x * static_cast<float>(tileSize.x), (y + 1) * static_cast<float>(tileSize.y)};

                const float left = tileX * static_cast<float>(tileSize.x);
                const float top = tileY * static_cast<float>(tileSize.y);
                quad[0].texCoords = {left, top};
                quad[1].texCoords = {left + tileSize.x, top};
                quad[2].texCoords = {left + tileSize.x, top + tileSize.y};
                quad[3].texCoords = {left, top + tileSize.y};
            }
        }

        states.texture = &tilesetTexture;
        target.draw(vertices, states);
    }
}
