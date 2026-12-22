#include <iostream>
#include <SFML/Graphics.hpp>

//poprawne wyświetlenie obrazu i działanie kodu (osobno)

class Pilka {
    private:
        int ex, ey;
        int x, y;
        int vx, vy;
        int radius;

    public:
        Pilka(int startx, int starty, int svx, int svy, int sradius, int exs, int eys);

        void przesun();
        void odbijy() { vy = -vy; }
        void odbijx() { vx = -vx; }
        void kolizjasciana();

        int getx() { return x; }
        int gety() { return y; }
};

Pilka::Pilka(int startx, int starty, int svx, int svy, int sradius, int exs, int eys)
    : x(startx), y(starty), vx(svx), vy(svy), ex(exs), ey(eys)
{
    radius = (sradius >= 0) ? sradius : 1;
}

void Pilka::przesun() {
    x += vx;
    y += vy;
}

void Pilka::kolizjasciana() {
    if(getx() < 0 || getx() > ex) {
        odbijx();
        std::cout << "BOOM X\n";
    }
    if(gety() < 0 || gety() > ey) {
        odbijy();
        std::cout << "BOOM Y\n";
    }
}

int main() {
    sf::RenderWindow window(sf::VideoMode(640, 480), "symulacja pilki");
    sf::CircleShape shape(100.f);
    shape.setPosition(100, 100);
    shape.setFillColor(sf::Color::White);

    while (window.isOpen()){
        sf::Event event;
        while (window.pollEvent(event)){
            if (event.type == sf::Event::Closed)
                window.close();
        }





        window.clear();
        window.draw(shape);
        window.display();
    }

    Pilka p1(300, 100, -3, -3, 20, 640, 480);
    for(int i = 0; i < 100; i++) {
        p1.przesun();
        p1.kolizjasciana();
        std::cout << "x= " << p1.getx() << " y= " << p1.gety() << "\n";
    }
    return 0;
}