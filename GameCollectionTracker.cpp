#include <iostream>
#include <string>
#include "Game.h"
#include "GameCollection.h"

int main() {
	GameCollection collection;

	collection.addGame("Overwatch");
	collection.addGame("Minecraft", "03/10/2012", "Adventure", 9.9);

	collection.printGames();
	collection.printGames();

	return 0;
}
