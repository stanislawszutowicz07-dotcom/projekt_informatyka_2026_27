#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <fstream>

struct BlockData {
    float x, y;
    int hp;
};

class GameSave {
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;
    int punkty = 0;

public:
    void capture(const Paletka& paletka, const Pilka& pilka,
                 const std::vector<Stone>& bloki, int pkt)
    {
        paddlePosition = sf::Vector2f(paletka.getX(), paletka.getY());
        ballPosition   = sf::Vector2f(pilka.getx(), pilka.gety());
        ballVelocity   = sf::Vector2f(pilka.getVx(), pilka.getVy());
        punkty = pkt;

        blocks.clear();
        blocks.reserve(bloki.size());
        for (const Stone& b : bloki) {
            sf::Vector2f pos = b.getPosition();
            blocks.push_back({pos.x, pos.y, b.getHP()});
        }int blocksCount;
    }
    bool saveToFile(const std::string& filename);
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, int& pkt) const;

    // gettery, przydadzą się przy wczytywaniu stanu
    const sf::Vector2f& getPaddlePosition() const { return paddlePosition; }
    const sf::Vector2f& getBallPosition()   const { return ballPosition; }
    const sf::Vector2f& getBallVelocity()   const { return ballVelocity; }
    const std::vector<BlockData>& getBlocks() const { return blocks; }
};

bool GameSave::saveToFile(const std::string& filename){
    std::ofstream file(filename);
    if(!file.is_open()) return false;

    file << paddlePosition.x << " " << paddlePosition.y << "\n";

    file << ballPosition.x << " " << ballPosition.y << "\n"
         << ballVelocity.x << " " << ballVelocity.y << "\n";

    file << punkty << "\n";

    file <<blocks.size() << "\n";

    for (const auto& block : blocks){
        file << block.x << " " << block.y << " " << block.hp << "\n";
    };

    file.close();
    return true;
}

bool GameSave::loadFromFile(const std::string& filename){
    std::ifstream file(filename);
    if (!file.is_open()) return false;

    std::string label;
    sf::Vector2f paddle, ballPos, ballVel;
    int blocksCount = 0;
    int pkt = 0;

    if (!(file >> paddle.x >> paddle.y)) return false;
    if (!(file >> ballPos.x >> ballPos.y)) return false;
    if (!(file >> ballVel.x >> ballVel.y)) return false;
    if (!(file >> pkt)) return false;
    if (!(file >> blocksCount) || blocksCount < 0 || blocksCount > 10000) return false;
    
    //file >> label >> blocksCount;
    //blocks.clear();

    std::vector<BlockData> loaded;
    loaded.reserve(blocksCount);
    for (int i = 0; i < blocksCount; ++i){
        BlockData d;
        if(!(file >> d.x >> d.y >> d.hp)) return false;
        d.hp = std::max(0, std::min(d.hp, 3));
        loaded.push_back(d);
        //float x, y;
        //int hp;
        //file >> x >> y >> hp;
        //blocks.push_back({x, y, hp});
    }

    
    paddlePosition = paddle;
    ballPosition = ballPos;
    ballVelocity = ballVel;
    punkty = pkt;
    blocks = loaded;

    std::cout << "paddle " << paddlePosition.x << " " << paddlePosition.y
          << " ball " << ballPosition.x << " " << ballPosition.y
          << " v " << ballVelocity.x << " " << ballVelocity.y << "\n";

    file.close();
    return true;
}

void GameSave::apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, int& pkt) const {

    p.setPosition(paddlePosition);

    b.reset(ballPosition, ballVelocity);

    sf::Vector2f size = stones.empty() ? sf::Vector2f(100.f, 25.f) : stones[0].getSize();

    pkt = punkty;

    stones.clear();

    //sf::Vector2f size();
    for (const auto& data : blocks) {
        stones.emplace_back(sf::Vector2f(data.x, data.y), size, data.hp);
    }
}