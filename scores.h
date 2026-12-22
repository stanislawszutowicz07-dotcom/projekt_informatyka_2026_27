#include <SFML/Graphics.hpp>
#include <fstream>
#include <vector>
#include <deque>
#include <string>
#include <stdexcept>

class ScoresScreen {
private:
    sf::Font font;
    sf::Text naglowek;
    std::vector<sf::Text> linie;
    float w, h;

public:
    ScoresScreen(float width, float height) : w(width), h(height) {
        if (!font.loadFromFile("LiberationSans-Regular.ttf"))
            throw std::runtime_error("Nie mozna wczytac czcionki");

        naglowek.setFont(font);
        naglowek.setCharacterSize(36);
        naglowek.setFillColor(sf::Color::Cyan);
        naglowek.setString("Ostatnie wyniki");
        naglowek.setPosition(w / 4, 60.f);
    }

    void load(const std::string& plik = "scoreboard.txt", std::size_t ile = 5) {
        std::deque<std::string> ostatnie;
        std::ifstream f(plik);
        std::string linia;
        while (std::getline(f, linia)) {
            if (linia.empty()) continue;
            ostatnie.push_back(linia);
            if (ostatnie.size() > ile) ostatnie.pop_front();   // zostaje tylko 'ile' ostatnich
        }

        if (ostatnie.empty())
            ostatnie.push_back("Brak wynikow");

        linie.clear();
        float y = 140.f;
        for (auto it = ostatnie.rbegin(); it != ostatnie.rend(); ++it) {   // najnowszy na górze
            sf::Text t;
            t.setFont(font);
            t.setCharacterSize(24);
            t.setFillColor(sf::Color::White);
            t.setString(*it);
            t.setPosition(w / 4, y);
            linie.push_back(t);
            y += 40.f;
        }
    }

    void draw(sf::RenderTarget& target) {
        target.draw(naglowek);
        for (const sf::Text& t : linie)
            target.draw(t);
    }
};