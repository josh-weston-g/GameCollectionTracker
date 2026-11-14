#include <iostream>
#include <string>
#include "Game.h"
#include "GameCollection.h"

// PC Filepath - C:/Users/Josh/Documents/code/GameCollectionTracker/data/games.csv
// Laptop Filepath - C:/Users/joshw/source/repos/josh-weston-g/GameCollectionTracker/data/games.csv

int main() 
{
	// Initial setup - create GameCollection object and attempt to load existing collection
	GameCollection collection;

	if (!collection.loadCollection("C:/Users/joshw/source/repos/josh-weston-g/GameCollectionTracker/data/games.csv")) {
		std::cout << "Unable to load game collection. Please restart and try again.\n";
	}

	collection.printGames();

	collection.searchGame("Overwatch");
	collection.searchGame("GTA 6");

	// Save game collection at end
	if (!collection.saveCollection("C:/Users/joshw/source/repos/josh-weston-g/GameCollectionTracker/data/games.csv")) {
		std::cout << "Unable to save game collection.\n";
	}

	return 0;
}