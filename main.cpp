#include <iostream>
#include <SFML/Graphics.hpp>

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
        void rysuj(sf::RenderTarget& target) { target.draw(shape); }

        float getx() const { return x; }
        float gety() const { return y; }
        float getVx() const;
        float getVy() const;
        float getRadius() const;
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
    
    sf::FloatRect pal(p.getX(), p.getY(), p.detSzerokosc(), p.getWysokosc());
    //sf::FloatRect getBounds() const {return shape.getGlobalBounds();}

    float ccpx = std::max(pal.left, std::min(x, pal.left + pal.width));
    float ccpy = std::max(pal.top, std::min(y, pal.top + pal.height));
    float cpx = x - ccpx;
    float cpy = y - ccpy;
    return (cpx * cpx + cpy * cpy) <= radius * radius;
}



int main() {
    const unsigned int szer = 640, wys = 480;

    sf::RenderWindow window(sf::VideoMode(szer, wys), "symulacja pilki");
    window.setFramerateLimit(60);

    // Pilka tworzona RAZ, przed petla - inaczej co klatke wracalaby na start.
    Pilka p1(300, 100, -3, -3, 20, szer, wys);

    Paletka x1(100, 460, 60, 10, 10);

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
        x1.clampToBounds(60);

        if (p1.collidePaddle(x1)){
            p1.odbijy();
        };

        window.clear();
        p1.rysuj(window);
        x1.draw(window);
        window.display();
    }

    return 0;
}