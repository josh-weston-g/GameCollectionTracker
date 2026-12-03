#include <iostream>
#include <string>
#include <cstdlib>
#include <Windows.h>
#include "Game.h"
#include "GameCollection.h"
#include "CommandHandlers.h"

// Filepaths for CSV location on different machines - used during development
const std::string PC = "C:/Users/Josh/Documents/code/GameCollectionTracker/data/games.csv";
const std::string LAPTOP = "C:/Users/joshw/source/repos/josh-weston-g/GameCollectionTracker/data/games.csv";

// Function to show the standard interface the user interacts with
// This will show the user the current list of games, and show them the standard list of command options
// This function only prints to the user, user interaction is not done through this function
static void printInterface(GameCollection& collection) {
	// Clear the console each time
	std::system("cls");
	
	// Print the game collection
	collection.printGames();

	// Print the command options.
	std::cout << "\nPlease type in an option or number from the list below:\n"
			  << "1. Add a game (add)\n"
			  << "2. Search for a game (search)\n"
			  << "3. Update the information for a game (update)\n"
			  << "4. Remove a game (remove)\n"
			  << "5. Save the current collection (save) - collection will be saved automatically on exit\n"
			  << "6. Quit the application (quit)\n";
}

int main() 
{
	// Initialise GameCollection and attempt to load existing records - exit application if failed to load game collection.
	// A missing collection does not count as a failure
	GameCollection collection;
	if (!collection.loadCollection(LAPTOP)) {
		std::cout << "Unable to load existing game collection. Please try again";
		return 1;
	}

	// MAIN APP LOOP
	std::string command;
	
	// Get the command from the user
	// This loops until the user decides to exit the application
	while (command != "quit" && command != "6") {
		printInterface(collection);

		std::cout << "Option: ";
		std::getline(std::cin, command);

		// Check what command the user entered and then get the necessary information
		// Each commands' logic lives inside `CommandHandlers.cpp`
		if (command == "add" || command == "1") {
			handleAdd(collection);
		}
		else if (command == "search" || command == "2") {
			handleSearch(collection);
		}
		else if (command == "update" || command == "3") {
			handleUpdate(collection);
		}
		else if (command == "remove" || command == "4") {
			handleRemove(collection);
		}
		else if (command == "save" || command == "5") {
			handleSave(collection, LAPTOP);
		}
		else if (command == "quit" || command == "6") {
			continue;
		}
		else {
			std::cout << "Unknown command. Please enter one of the six listed commands.";
			// Sleep so the user has time to read the warning message
			Sleep(3000);
		}
	}

	// Save the collection on application exit
	collection.saveCollection(LAPTOP);

	return 0;
}