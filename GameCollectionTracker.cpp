#include <iostream>
#include <string>
#include "Game.h"
#include "GameCollection.h"

int main() 
{
	// Initial setup
	GameCollection collection;
	collection.loadCollection("C:/Users/Josh/Documents/code/GameCollectionTracker/data/games.csv");

	collection.printGames();

	collection.searchGame("Overwatch");
	collection.searchGame("Minecraft");

	return 0;
}