#include <iostream>
#include <SFML/Graphics.hpp>
#include <array>
#include <vector>
#include <cmath>
#include <algorithm>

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
        void clampToBounds(float width);
        void draw(sf::RenderTarget& target) {target.draw(shape);};

        float getX() const {return x;};
        float getY() const {return y;};
        float detSzerokosc() const {return szerokosc;};
        float getWysokosc() const {return wysokosc;};

};


class Pilka {
    private:
        float ex, ey;      // szerokosc i wysokosc okna
        float x, y;        // srodek pilki
        float vx, vy;      // predkosc (piksele na klatke)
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
        void rysuj(sf::RenderTarget& target) { target.draw(shape); }

        float getx() const { return x; }
        float gety() const { return y; }
        float getVx() const;
        float getVy() const;
        float getRadius() const;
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
};


// Jeden konstruktor: najpierw inicjalizujemy pola, potem ustawiamy ksztalt.
// Kolejnosc na liscie inicjalizacyjnej = kolejnosc deklaracji pol w klasie.
Pilka::Pilka(float startx, float starty, float svx, float svy, float sradius, float exs, float eys)
    : ex(exs), ey(eys),
      x(startx), y(starty),
      vx(svx), vy(svy),
      radius(sradius > 0 ? sradius : 1)
{
    shape.setRadius(radius);
    shape.setOrigin(radius, radius);   // srodek kola w punkcie (x, y)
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
    : m_punktyZycia(L), m_jestZniszczony(false)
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

void Paletka::clampToBounds(float szerokosc){
    if (x - szerokosc/2 < 0){
        x = szerokosc/2;
        shape.setPosition(x, y);
    }

    if (x + szerokosc/2 > 640){
        x = 640 - szerokosc/2;
        shape.setPosition(x, y);
    }
}

void Pilka::przesun() {
    x += vx;
    y += vy;
    shape.setPosition(x, y);
}

void Pilka::kolizjasciana() {
    // Uwzgledniamy promien: odbija sie krawedz pilki, nie jej srodek.
    // Dodatkowo cofamy pilke do wnetrza okna, zeby nie "przykleila sie" do sciany.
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
        y = ey - radius;
        odbijy();
        std::cout << "BOOM Y\n";
    }

    shape.setPosition(x, y);
}

bool Pilka::collidePaddle(const Paletka& p) {
    
    sf::FloatRect pal(p.getX() - p.detSzerokosc() / 2, p.getY() - p.getWysokosc() / 2, p.detSzerokosc(), p.getWysokosc());
    //sf::FloatRect getBounds() const {return shape.getGlobalBounds();}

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

int main() {
    const unsigned int szer = 640, wys = 480;

    sf::RenderWindow window(sf::VideoMode(szer, wys), "symulacja pilki");
    window.setFramerateLimit(60);

    // Pilka tworzona RAZ, przed petla - inaczej co klatke wracalaby na start.
    Pilka p1(320, 300, -3, -3, 20, szer, wys);

    Paletka x1(100, 460, 100, 10, 10);

    std::vector<Stone> bloki;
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


    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // Jeden krok ruchu na klatke.
        p1.przesun();
        p1.kolizjasciana();
        x1.moveLeft();
        x1.moveRight();
        x1.clampToBounds(100);

        //if (p1.collidePaddle(x1)){
        //    p1.odbijy();
        //};

        p1.collidePaddle(x1);

        for (Stone& blok : bloki) {
            if (!blok.isDestroyed() && p1.kolizjaBlok(blok.getGlobalBounds())) {
                blok.trafienie();
                p1.przesun();
                break;
            }
        }

        window.clear();
        p1.rysuj(window);
        x1.draw(window);
        for (const Stone& blok : bloki){
            blok.draw(window);
        };
        window.display();
    }

    return 0;
}