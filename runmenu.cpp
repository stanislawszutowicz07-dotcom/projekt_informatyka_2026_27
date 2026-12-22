#pragma once
#include "menu.h"   
#include "Game.h"


enum class GameState { Menu, Playing, Scores, Exiting };

void zakonczGre(Ending e, GameState& stan) {
	switch (e) {
		case Ending::Win: std::cout << "Wygrales!\n"; break;
		case Ending::Lose: std::cout << "Przegrales!\n"; break;
		case Ending::Secret_3rd_option: std::cout << "Sicnorp\n"; break;
	}
	stan = GameState::Menu;
}

enum class GameState { Menu, Playing, Scores, Exiting };

int main()
{
	int menu_selected_flag = 0;
	sf::RenderWindow window(sf::VideoMode(800, 600), "My window");// utworz okno
	Menu menu(window.getSize().x, window.getSize().y);
	sf::Event event;
	Game game(window.getSize().x, window.getSize().y);
	GameState currentState = GameState::Menu;
	sf::Clock zegar;
	sf::Time dt = zegar.restart();
	window.setFramerateLimit(60);
	// petla wieczna - dopoki okno jest otwarte
	while (window.isOpen())
	{
		// w kazdej iteracji petli sprawdzaj zdarzenia
		
		while (window.pollEvent(event))
		{
			// jezeli odebrano zdarzenie "Closed" zamknij okno
			if (event.type == sf::Event::Closed)
				window.close();
			//jezeli nacisnieto jakikolwiek przycisk
			if (event.type == sf::Event::KeyPressed)
			{//obsluga menu z poziomu klawiszy (strzalki)
				if (event.key.code == sf::Keyboard::Up)
				{
					//myDelay(250);
					menu.przesunG();
				}
					
				if (event.key.code == sf::Keyboard::Down)
				{
					//myDelay(250);
					menu.przesunD();
				}
				if (menu_selected_flag == 0)
				{//uruchamianie procedur na skutek wyboru menu (wybor poziomu menu to ENTER))
					if (event.key.code == sf::Keyboard::Enter && menu.getSelectedItem() == 0)
					{
						std::cout << "Uruchamiam gre..." << std::endl;
						menu_selected_flag = 1;
						currentState = GameState::Playing;
    					break;
					}
						
					if (event.key.code == sf::Keyboard::Enter && menu.getSelectedItem() == 1)
					{
						std::cout << "Najlepsze wyniki..." << std::endl;
						menu_selected_flag = 1;
						currentState = GameState::Scores;
						break;
					}
						
					if (event.key.code == sf::Keyboard::Enter && menu.getSelectedItem() == 2)
					{
						std::cout << "Koniec gry..." << std::endl;
						menu_selected_flag = 1;
						currentState = GameState::Exiting;
						break;
					}
						
				}
				
					
			}			
		}
		


		// wyczysc obszar rysowania
		window.clear();
		

		// tutaj umiesc procedury rysujace...
		if(currentState == GameState::Playing){
			game.update(dt);
			game.render(window);
			if (game.czyKoniec()){
				//currentState = GameState::Menu;
				menu_selected_flag = 0;
				game = Game(window.getSize().x, window.getSize().y);
				zakonczGre(game.getEnding(), currentState);
			}
		}	
		if(currentState == GameState::Exiting) window.close();
		// window.draw(...);
		//if(currentState == GameState::Playing) game.render(window);
		if(currentState == GameState::Menu)
			menu.draw(window);
			

		// ostatnia czynnosc - wyswietl okno wraz zawartoscia
		window.display();
	}

	return 0;
}