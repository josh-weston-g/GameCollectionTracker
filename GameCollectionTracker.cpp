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

	// Show overwatch with no details
	collection.searchGame("Overwatch");

	// Update "Overwatch" genre field - should return true
	if (collection.updateGame("Overwatch", GameField::genre, "Shooter")) {
		std::cout << "Updated Overwatch successfully\n";
	}

	// Show updated "Overwatch" details
	collection.searchGame("Overwatch");

	// Update "Overwatch" rating field - should return true
	if (collection.updateGame("Overwatch", GameField::rating, 9.5)) {
		std::cout << "Updated Overwatch successfully";
	}

	// Show updated "Overwatch" details
	collection.searchGame("Overwatch");

	// Attempt to update "Overwatch" genre field with a float - should return false
	if (!collection.updateGame("Overwatch", GameField::genre, 9.5)) {
		std::cout << "Error: Cannot set genre to type double";
	}

	// Show "Overwatch" details were not changed
	collection.searchGame("Overwatch");

	// Attempt to update "Overwatch" rating field with a string - should return false
	if (!collection.updateGame("Overwatch", GameField::rating, "Test")) {
		std::cout << "Error: Cannot set rating to type string";
	}

	// Show "Overwatch" details were not cahnged
	collection.searchGame("Overwatch");

	// Attempy to update game that does not exist - should return false
	if (!collection.updateGame("game", GameField::genre, "test")) {
		std::cout << "Error: Cannot update non-existant game\n";
	}
}