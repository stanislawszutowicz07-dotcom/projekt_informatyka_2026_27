#include <iostream>
#include <SFML/Graphics.hpp>
#include <array>
#include <vector>
#include <cmath>
#include <algorithm>
#include <SFML/System/Clock.hpp>
#include <string>
#include <stdexcept>

class Paletka {
    private:
        float x;
        float y;
        float szerokosc;
        float wysokosc;
        float predkosc;
        sf::RectangleShape shape;
    public:
        Paletka(float sx, float sy, float ssz, float swy, float spr);
        void moveLeft();
        void moveRight();
        void clampToBounds(float width, float theOtherWidth);
        void draw(sf::RenderTarget& target) {target.draw(shape);};
        float getX() const {return x;};
        float getY() const {return y;};
        float detSzerokosc() const {return szerokosc;};
        float getWysokosc() const {return wysokosc;};
        void setPosition(sf::Vector2f pos);
};

class Pilka {
    private:
        float ex, ey;     
        float x, y;        
        float vx, vy;      
        float radius;
        sf::CircleShape shape;
    public:
        Pilka(float startx, float starty, float svx, float svy, float sradius, float exs, float eys);
        void przesun();
        void odbijy() { vy = -vy; }
        void odbijx() { vx = -vx; }
        void kolizjasciana();
        bool collidePaddle(const Paletka& p);
        bool kolizjaBlok(const sf::FloatRect& r);
        bool kolizjaPodloga() const {return y + radius > ey;};
        void rysuj(sf::RenderTarget& target) { target.draw(shape); }
        float getx() const { return x; }
        float gety() const { return y; }
        float getVx() const {return vx;}
        float getVy() const {return vy;}
        float getRadius() const {return radius;}
        void reset(sf::Vector2f pos, sf::Vector2f vel);
};

class Stone : public sf::RectangleShape {
    private:
        int m_punktyZycia;
        bool m_jestZniszczony;
        static const std::array<sf::Color, 4> m_colorLUT;
    public:
        Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L);
        void trafienie();
        void aktualizujKolor();
        bool isDestroyed() const;
        void draw(sf::RenderTarget &target) const;
        int getHP () const {return m_punktyZycia;};
};

#include "GameSave.h"

Pilka::Pilka(float startx, float starty, float svx, float svy, float sradius, float exs, float eys)
    : ex(exs), ey(eys),
      x(startx), y(starty),
      vx(svx), vy(svy),
      radius(sradius > 0 ? sradius : 1)
{
    shape.setRadius(radius);
    shape.setOrigin(radius, radius);  
    shape.setPosition(x, y);
    shape.setFillColor(sf::Color::White);
}

Paletka::Paletka(float sx, float sy, float ssz, float swy, float spr)
    : x(sx), y(sy), szerokosc(ssz), wysokosc(swy), predkosc(spr)
{
    shape.setSize({szerokosc, wysokosc});
    shape.setOrigin(szerokosc/2, wysokosc/2);
    shape.setPosition(x, y);
    shape.setFillColor(sf::Color::White);
}

Stone::Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
    : m_punktyZycia(L), m_jestZniszczony(L <= 0)
{
    this->setPosition(startPos);
    this->setSize(rozmiar);
    this->setOutlineThickness(2.f);
    aktualizujKolor();
}

void Stone::trafienie(){  
    m_punktyZycia -= 1;
    aktualizujKolor();
    if (m_punktyZycia <= 0){
        m_jestZniszczony = true;
    };   
}

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent,
    sf::Color::Red,
    sf::Color::Yellow,
    sf::Color::Blue
};

void Stone::aktualizujKolor(){
    this->setFillColor(m_colorLUT[m_punktyZycia]);
}

bool Stone::isDestroyed() const {return m_jestZniszczony;}

void Stone::draw(sf::RenderTarget &target) const {
    if (m_jestZniszczony == false){
        target.draw(*this);
    }
}

void Paletka::moveLeft(){
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)){
        x -= predkosc;
        shape.setPosition(x, y);
    }
}

void Paletka::moveRight(){
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)){
        x += predkosc;
        shape.setPosition(x, y);
    }
}

void Paletka::clampToBounds(float szerokosc, float szerOkna){
    if (x - szerokosc/2 < 0){
        x = szerokosc/2;
        shape.setPosition(x, y);
    }
    if (x + szerokosc/2 > szerOkna){
        x = szerOkna - szerokosc/2;
        shape.setPosition(x, y);
    }
}

void Paletka::setPosition(sf::Vector2f pos){
    x = pos.x; y = pos.y; shape.setPosition(x, y);
}

void Pilka::reset(sf::Vector2f pos, sf::Vector2f vel){
    x = pos.x; y = pos.y; vx = vel.x; vy = vel.y;
    shape.setPosition(x, y);
}

void Pilka::przesun() {
    x += vx;
    y += vy;
    shape.setPosition(x, y);
}

void Pilka::kolizjasciana() {
    if (x - radius < 0) {
        x = radius;
        odbijx();
        std::cout << "BOOM X\n";
    } else if (x + radius > ex) {
        x = ex - radius;
        odbijx();
        std::cout << "BOOM X\n";
    }
    if (y - radius < 0) {
        y = radius;
        odbijy();
        std::cout << "BOOM Y\n";
    } else if (y + radius > ey) {
        //y = ey - radius;
        //odbijy();
        std::cout << "BOOM Y\n";
    }
    shape.setPosition(x, y);
}

bool Pilka::collidePaddle(const Paletka& p) {
    
    sf::FloatRect pal(p.getX() - p.detSzerokosc() / 2, p.getY() - p.getWysokosc() / 2, p.detSzerokosc(), p.getWysokosc());

    float ccpx = std::max(pal.left, std::min(x, pal.left + pal.width));
    float ccpy = std::max(pal.top, std::min(y, pal.top + pal.height));
    float cpx = x - ccpx;
    float cpy = y - ccpy;

    if (cpx * cpx + cpy * cpy > radius * radius) return false;

    if (std::abs(cpx) > std::abs(cpy)){
        vx = cpx > 0 ? std::abs(vx) : -std::abs(vx);
    } else {
        vy = cpy > 0 ? std::abs(vy) : -std::abs(vy);
    } return true;
}

bool Pilka::kolizjaBlok(const sf::FloatRect& r){
    float px = std::max(r.left, std::min(x, r.left + r.width));
    float py = std::max(r.top, std::min(y, r.top + r.height));
    float dx = x - px;
    float dy = y - py;

    if (dx * dx + dy * dy > radius * radius) return false;

    if (std::abs(dx) > std::abs(dy)){
        vx = dx > 0 ? std::abs(vx) : -std::abs(vx);
    } else {
        vy = dy > 0 ? std::abs(vy) : -std::abs(vy);
    } return true;
}

enum class Ending {Win, Lose, Secret_3rd_option };

class Game {
    private:
        //sf::RenderWindow window;
        //sf::Clock m_deltaClock;
        Paletka x1;
        Pilka p1;
        std::vector<Stone> bloki;
        void processEvents();
        float szer, wys;
        bool koniec = false;
        Ending scenario;
        int score = 0;
        sf::Font font;
        sf::Text licznik;
        
    public:
        Game(float szer, float wys);
        void update(sf::Time dt);
        void render(sf::RenderTarget& target);
        //void run(); //do usuniecia?
        bool czyKoniec() const {return koniec;}
        Ending getEnding() const {return scenario;}
        GameSave zrobZdjecie() const;
        bool zapiszZdjecie(const std::string& plik) const;
        bool wczytajGre(const std::string& plik);
        int getPunkty() const {return score;};
};

Game::Game(float szer, float wys)
    : //window(sf::VideoMode(640,480), "symulacja pilki"),
      szer(szer), wys(wys),
      x1(szer / 2, 460, szer * 5/32, 10, 10),
      p1(szer / 2, wys / 2, -3, -3, 20, szer, wys)
{
    //window.setFramerateLimit(60);
    
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (szer - (ILOSC_KOLUMN + 1) * 2.f) / ILOSC_KOLUMN;
    for (int i = 0; i < ILOSC_KOLUMN; i++){
        for (int j = 0; j < ILOSC_WIERSZY; j++){
            float posX = 2.f + i * (ROZMIAR_BLOKU_X + 2.f);
            float posY = j * ROZMIAR_BLOKU_Y + 2.f + 50.f;
            int L = (j < 1) ? 3 : (j < 3) ? 2 : 1;
            bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        };
    }
    if (!font.loadFromFile("LiberationSans-Regular.ttf"))
        throw std::runtime_error("Nie mozna wczytac czcionki");
    licznik.setFont(font);
    licznik.setCharacterSize(20);
    licznik.setFillColor(sf::Color::White);
};

GameSave Game::zrobZdjecie() const {
    GameSave s;
    s.capture(x1, p1, bloki, score);
    return s;
};

bool Game::zapiszZdjecie(const std::string& plik) const {
    GameSave s = zrobZdjecie();
    return zrobZdjecie().saveToFile(plik);
};

bool Game::wczytajGre(const std::string& plik){
    GameSave s;
    if (!s.loadFromFile(plik)) return false;
    s.apply(x1, p1, bloki, score);
    return true;
}

//void Game::processEvents(){
  //  sf::Event event;
    //    while (window.pollEvent(event)) {
      //      if (event.type == sf::Event::Closed)
        //        window.close();
        //}
//}



void Game::update(sf::Time dt){
    p1.przesun();
    p1.kolizjasciana();
    x1.moveLeft();
    x1.moveRight();
    x1.clampToBounds(szer * 5/32, szer);
    p1.collidePaddle(x1);
    for (Stone& blok : bloki) {
        if (!blok.isDestroyed() && p1.kolizjaBlok(blok.getGlobalBounds())) {
            blok.trafienie();
            p1.przesun();
            score = score + 1;
            std::cout << score << "\n" ;
            break;
        }
    }
    bool wszystkieZniszczone = std::all_of(bloki.begin(), bloki.end(), [](const Stone& b) {return b.isDestroyed();});
    if (wszystkieZniszczone){
        scenario = Ending::Win;
        koniec = true;
    }
    if (p1.kolizjaPodloga()){
        scenario = Ending::Lose;
        koniec = true;
    }
}

void Game::render(sf::RenderTarget& target){
    p1.rysuj(target);
    x1.draw(target);
    for (const Stone& blok : bloki){
        blok.draw(target);
    };

    licznik.setFont(font);
    licznik.setString(std::to_string(score));
    sf::FloatRect b = licznik.getLocalBounds();
    licznik.setOrigin(b.left + b.width, b.top + b.height);
    licznik.setPosition(szer - 10, wys - 10);
    target.draw(licznik);
}

bool zapiszWynik(int punkty, Ending e, const std::string& plik = "scoreboard.txt"){
    std::ofstream f(plik, std::ios::app);
    if (!f) return false;

    std::time_t t = std::time(nullptr);
    char data[32];
    std::strftime(data, sizeof data, "%Y-%m-%d %H:%M", std::localtime(&t));

    f << data << " " << punkty << " " << (e == Ending::Win ? "Wygrana" : "Przegrana") << "\n";
    return f.good();
}

//void Game::run(){
  //  while (window.isOpen()) {
    //    //processEvents();
      //  update();
        //render();
    //}
//}

// W pliku main.cpp:
//#include "Game.h"

//int main()
//{
//    Game game;
//    game.run();
//    return 0;
//}