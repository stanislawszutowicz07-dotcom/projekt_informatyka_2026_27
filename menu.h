#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>

#define MAX_LICZBA_POZIOMOW 4


class Menu
{

private:
	sf::Font font;
	std::vector <sf::Text>menu;//tablica elementow Text
	int selectedItem = 0;


public:
	Menu(float width, float height);
	
	void przesunG();//przesun do gory
	void przesunD();//przesun w dol
	int getSelectedItem() { return selectedItem; }//zwroc poziom menu
	void draw(sf::RenderWindow &window);//rysuj menu w oknie
};


Menu::Menu(float width, float height)
{	//laduj czcionke
    
    
	if (!font.loadFromFile("LiberationSans-Regular.ttf")) // I use Linux btw
	{
		return;
	}
    sf::Text t;//w SFML 3 obiekt Text musi miec konstruktor z par font
	//rysowanie elementow menu
	t.setFont(font);	
	t.setFillColor(sf::Color::Cyan);
	t.setString("Nowa gra");
	t.setPosition(sf::Vector2f(width / 4, height / (MAX_LICZBA_POZIOMOW + 1) * 1));
    menu.push_back(t);
	t.setFont(font);	
	t.setFillColor(sf::Color::White);
	t.setString("Wczytaj gre");
	t.setPosition(sf::Vector2f(width / 4, height / (MAX_LICZBA_POZIOMOW + 1) * 2));
    menu.push_back(t);
	t.setFont(font);
	t.setFillColor(sf::Color::White);
	t.setString("Ostatnie wyniki");
	t.setPosition(sf::Vector2f(width / 4, height / (MAX_LICZBA_POZIOMOW + 1) * 3));
	menu.push_back(t);
    t.setFont(font);
	t.setFillColor(sf::Color::White);
	t.setString("Wyjscie");
	t.setPosition(sf::Vector2f(width / 4, height / (MAX_LICZBA_POZIOMOW + 1) * 4));
    menu.push_back(t);
}

//rysowanie menu w biezacym oknie
void Menu::draw(sf::RenderWindow &window)
{
	for (int i = 0; i < MAX_LICZBA_POZIOMOW; i++)
	{
		window.draw(menu[i]);
	}
}


void Menu::przesunG()
{
	if (selectedItem >= 0 && selectedItem < MAX_LICZBA_POZIOMOW)
	{
		menu[selectedItem].setFillColor(sf::Color::White);
		menu[selectedItem].setStyle(sf::Text::Regular);
		selectedItem--;
		if (selectedItem < 0)
			selectedItem = MAX_LICZBA_POZIOMOW - 1;
		menu[selectedItem].setFillColor(sf::Color::Cyan);
		menu[selectedItem].setStyle(sf::Text::Bold);
	}
	
	
}

void Menu::przesunD()
{
	if (selectedItem >= 0 && selectedItem < MAX_LICZBA_POZIOMOW)
	{
		menu[selectedItem].setFillColor(sf::Color::White);
		menu[selectedItem].setStyle(sf::Text::Regular);
		selectedItem++;
		if (selectedItem >= MAX_LICZBA_POZIOMOW)
			selectedItem = 0;
		menu[selectedItem].setFillColor(sf::Color::Cyan);
		menu[selectedItem].setStyle(sf::Text::Bold);
	}
	
}

//funklcja opozniajaca

void myDelay(int opoznienie)
{
	sf::Clock zegar;
	sf::Time czas;
	while (1)
	{
		czas = zegar.getElapsedTime();
		if (czas.asMilliseconds() > opoznienie)
		{
			zegar.restart();
			break;
		}
			
	}	
}

class SplashScreen
{

private:
	sf::Font font;
	std::vector <sf::Text>splash;//tablica elementow Text

public:
	SplashScreen(float width, float height, std::string Sometext);
	//std::string Sometext;
	void draw(sf::RenderWindow &window);//rysuj menu w oknie
	void write(const std::string& napis);
};

SplashScreen::SplashScreen(float width, float height, std::string Sometext)
{	//laduj czcionke
    
    
	if (!font.loadFromFile("LiberationSans-Regular.ttf")) // I use Linux btw
	{
		return;
	}
    sf::Text t;//w SFML 3 obiekt Text musi miec konstruktor z par font
	//rysowanie elementow menu
	t.setFont(font);	
	t.setFillColor(sf::Color::Cyan);
	t.setString(Sometext);
	t.setPosition(sf::Vector2f(width / 4, height / 2));
    splash.push_back(t);
}

void SplashScreen::draw(sf::RenderWindow &window)
{
	window.draw(splash[0]);
}

