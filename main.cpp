#include <iostream>
#include <SFML/Graphics.hpp>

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
        void rysuj(sf::RenderWindow& window) { window.draw(shape); }

        float getx() const { return x; }
        float gety() const { return y; }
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

int main() {
    const unsigned int szer = 640, wys = 480;

    sf::RenderWindow window(sf::VideoMode(szer, wys), "symulacja pilki");
    window.setFramerateLimit(60);

    // Pilka tworzona RAZ, przed petla - inaczej co klatke wracalaby na start.
    Pilka p1(300, 100, -3, -3, 20, szer, wys);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // Jeden krok ruchu na klatke.
        p1.przesun();
        p1.kolizjasciana();

        window.clear();
        p1.rysuj(window);
        window.display();
    }

    return 0;
}