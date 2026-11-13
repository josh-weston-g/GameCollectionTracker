#include <iostream>
#include <string>
#include "Game.h"
#include "GameCollection.h"

int main() 
{
	// Initial setup - create GameCollection object and attempt to load existing collection
	GameCollection collection;

	if (!collection.loadCollection("C:/Users/Josh/Documents/code/GameCollectionTracker/data/games.csv")) {
		std::cout << "Unable to load game collection. Please restart and try again.";
	}

	collection.printGames();

	return 0;
}