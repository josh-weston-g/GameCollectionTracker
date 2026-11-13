#include <iostream>
#include <string>
#include "Game.h"
#include "GameCollection.h"

int main() {
	GameCollection collection;

	// Initial game setup
	collection.addGame("Overwatch");
	collection.addGame("Minecraft", "03/10/2012", "Adventure", 9.9);
	collection.printGames();

	// Search for "Overwatch"
	collection.searchGame("Overwatch");
	
	// Search for "Minecraft"
	collection.searchGame("Minecraft");

	// Create two games with the same name. One with all fields added to show they are two separate entries
	collection.addGame("GTA");
	collection.addGame("GTA", "19/11/26", "Action-adventure", 10);

	// Search for the duplicate game
	collection.searchGame("GTA");

	// Search for a game that does not exist
	collection.searchGame("no_game");

	return 0;
}
