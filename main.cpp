#pragma once
#include "menu.h"   
#include "Game.h"
#include "scores.h"


enum class GameState { Menu, Loading, Playing, Scores, Exiting, Display };

void zakonczGre(Ending e, GameState& stan) {
	switch (e) {
		case Ending::Win: std::cout << "Wygrales!\n"; break;
		case Ending::Lose: std::cout << "Przegrales!\n"; break;
		case Ending::Secret_3rd_option: std::cout << "Sicnorp\n"; break;
	}
	stan = GameState::Menu;
}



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
	GameSave snapshot;
	SplashScreen splash(window.getSize().x, window.getSize().y, "error");
	ScoresScreen scores(window.getSize().x, window.getSize().y);
	//Game savesnapshot;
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
						std::cout << "Wczytuje gre..." << std::endl;
						menu_selected_flag = 1;
						currentState = GameState::Loading;
    					break;
					}

					if (event.key.code == sf::Keyboard::Enter && menu.getSelectedItem() == 2)
					{
						std::cout << "Najlepsze wyniki..." << std::endl;
						menu_selected_flag = 1;
						scores.load();
						currentState = GameState::Scores;
						break;
					}
						
					if (event.key.code == sf::Keyboard::Enter && menu.getSelectedItem() == 3)
					{
						std::cout << "Koniec gry..." << std::endl;
						menu_selected_flag = 1;
						currentState = GameState::Exiting;
						break;
					}
						
				}
				if (currentState == GameState::Playing){
					if (event.key.code == sf::Keyboard::Escape){
						menu_selected_flag = 0;
						game = Game(window.getSize().x, window.getSize().y);
						zakonczGre(Ending::Secret_3rd_option, currentState);
					}
					if (event.key.code == sf::Keyboard::P) {
						snapshot = game.zrobZdjecie();
						std::cout <<"Zdjecie: " << snapshot.getBlocks().size() << "blokow\n";
					}
					if (event.key.code == sf::Keyboard::F5) {
						game.zapiszZdjecie("zapis.txt");
						std::cout <<"Zdjecie: " << snapshot.getBlocks().size() << "blokow\n";
					}
				}
				if (currentState == GameState::Scores) {
					if (event.key.code == sf::Keyboard::Escape){
						menu_selected_flag = 0;
						currentState = GameState::Menu;
					}
				}
					
			}			
		}
		


		// wyczysc obszar rysowania
		window.clear();
		
		if(currentState == GameState::Loading){
			if(game.wczytajGre("zapis.txt")){
				currentState = GameState::Playing;
			} else {
				std::cout << "Nie mozna wczytac zapisu\n";
				currentState = GameState::Menu;
				menu_selected_flag = 0;
			}
			//break;

		}

		// tutaj umiesc procedury rysujace...
		if(currentState == GameState::Playing){
			game.update(dt);
			game.render(window);
			if (game.czyKoniec()){
				//currentState = GameState::Menu;
				if (game.getEnding() == Ending::Win){
					Ending e = game.getEnding();
					zapiszWynik(game.getPunkty(), e);
					window.clear();
					SplashScreen splash(window.getSize().x, window.getSize().y, "Wygrales!");
					splash.draw(window);
					window.display();
					myDelay(2000);
				}
				if (game.getEnding() == Ending::Lose){
					Ending e = game.getEnding();
					zapiszWynik(game.getPunkty(), e);
					currentState = GameState::Display;
					window.clear();
					SplashScreen splash(window.getSize().x, window.getSize().y, "Przegrales!");
					splash.draw(window);
					window.display();
					myDelay(2000);
				}
				zakonczGre(game.getEnding(), currentState);
				game = Game(window.getSize().x, window.getSize().y);
				menu_selected_flag = 0;
			}
		}	
		if(currentState == GameState::Exiting) window.close();
		// window.draw(...);
		//if(currentState == GameState::Playing) game.render(window);
		if(currentState == GameState::Menu)
			menu.draw(window);
			
		if(currentState == GameState::Scores)
			scores.draw(window);
		
		if(currentState == GameState::Display)
			splash.draw(window);
		// ostatnia czynnosc - wyswietl okno wraz zawartoscia
		window.display();
	}

	return 0;
}