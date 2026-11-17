#include <iostream>
#include <string>
#include <stdexcept>
#include <Windows.h>
#include <cstdlib>
#include "CommandHandlers.h"

void handleAdd(GameCollection& collection)
{
	std::string name, releaseDate, genre;
	double rating = -1;

	std::cout << "\nYou have chosen add. Please enter the new game information.\n";

	// Get game name - make sure it is not blank. Continue to ask the user if it is
	bool blank = false;
	// Checks that game name is not made up on entirely whitespaces i.e. contains actual characters
	while (name.find_first_not_of(" \t\n\r") == std::string::npos) {
		if (blank) {
			std::cout << "Game name cannot be blank\n";
		}

		std::cout << "Game name: ";
		std::getline(std::cin, name);
		blank = true;
	}

	// Get release date. This can be blank
	std::cout << "Release date - dd/mm/yy (press enter to leave blank): ";
	std::getline(std::cin, releaseDate);

	// Get genre. This can be blank
	std::cout << "Genre (press enter to leave blank): ";
	std::getline(std::cin, genre);

	// Get rating. This can be blank, but if so, rating must remain -1
	// We also must check that the rating entered is a number between 0.0 and 10.0
	// User enters a rating and we store it as a string. We attempt to convert it to a double. If this fails then it was an ivalid input
	// It this succeeds, then we check the range of the input
	bool isValid = false;
	bool isValidNote = false;
	while (!isValid) {
		if (isValidNote) {
			std::cout << "Invalid input, please make sure you enter a number between 0.0 - 10.0\n";
		}
		std::cout << "Rating - between 0.0 - 10.0 (press enter to leave blank): ";
		std::string ratingCheck;
		std::getline(std::cin, ratingCheck);

		// Remove any trailing whitespaces as std::stod will pick these up and our input validation logic will treat this as invalid
		ratingCheck.erase(ratingCheck.find_last_not_of(" \t\n\r") + 1);

		if (ratingCheck == "") {
			isValid = true;
			continue;
		}

		double tempRating;
		std::size_t inputCharacters; // Used to check the length on the input string because std::stod can turn something like "8.5abc" into a double
		try {
			tempRating = std::stod(ratingCheck, &inputCharacters);
		}
		catch (const std::invalid_argument& e) {
			isValidNote = true;
			continue;
		}
		catch (const std::out_of_range& e) {
			isValidNote = true;
			continue;
		}

		// Check that the correct amount of characters were actually entered compared to what was converted
		// This checks for things such as "8.5abc" -> 8.5
		if (inputCharacters != ratingCheck.length()) {
			isValidNote = true;
			continue;
		}

		if (tempRating >= 0.0 && tempRating <= 10.0) {
			rating = tempRating;
			isValid = true;
		}
		else {
			isValidNote = true;
		}
	}

	// Add the validated game information to the collection
	collection.addGame(name, releaseDate, genre, rating);
}

void handleSearch(GameCollection& collection)
{
	std::cout << "\nYou have chosen search. Please enter the name of the game you would like to search for.\n";

	// Get game name - make sure it is not blank. Continue to ask the user if it is
	bool blank = false;
	std::string name;
	// Checks that game name is not made up on entirely whitespaces i.e. contains actual characters
	while (name.find_first_not_of(" \t\n\r") == std::string::npos) {
		if (blank) {
			std::cout << "Game name cannot be blank\n";
		}

		std::cout << "Game name: ";
		std::getline(std::cin, name);
		blank = true;
	}

	// Clear the screen and display the searched game
	// User will then press enter to leave the search result display
	std::system("cls");
	collection.searchGame(name);
	std::cout << "\nPress enter to return to main screen";
	std::cin.get();
}

void handleUpdate(GameCollection& collection)
{
	// Game name search needs to happen here, not in the function like it currently does ===================================================================================
	std::cout << "\nYou have chosen search. Please enter the name of the game you would like to update.\n";

	// Get game name - make sure it is not blank. Continue to ask the user if it is
	bool blank = false;
	std::string name;
	// Checks that game name is not made up on entirely whitespaces i.e. contains actual characters
	while (name.find_first_not_of(" \t\n\r") == std::string::npos) {
		if (blank) {
			std::cout << "Game name cannot be blank\n";
		}

		std::cout << "Game name: ";
		std::getline(std::cin, name);
		blank = true;
	}

	std::system("cls");
	std::cout << "Updating \"" << name << "\". Please select the field you would like to update\n";
	std::cout << "1. Release Date (date)\n"
			  << "2. Genre (genre)\n"
			  << "3. Rating (rating)\n";

	std::string command;
	bool validCommand = false;
	// Use a while loop to keep asking the user for a command until they enter a valid one
	while (!validCommand) {
		std::cout << "Option: ";
		std::getline(std::cin, command);

		if (command == "date" || command == "1" || command == "genre" || command == "2" || command == "rating" || command == "3") {
			validCommand = true;
		}
		else {
			std::cout << "Invalid option. Please enter one of the three options.\n";
		}
	}
}

void handleRemove(GameCollection& collection)
{
	std::cout << "\nYou have chosen remove. Please enter the name of the game you would like to remove.\n";

	// Get game name - make sure it is not blank. Continue to ask the user if it is
	bool blank = false;
	std::string name;
	// Checks that game name is not made up on entirely whitespaces i.e. contains actual characters
	while (name.find_first_not_of(" \t\n\r") == std::string::npos) {
		if (blank) {
			std::cout << "Game name cannot be blank\n";
		}

		std::cout << "Game name: ";
		std::getline(std::cin, name);
		blank = true;
	}

	if (collection.removeGame(name)) {
		std::cout << "Successfully removed \"" << name << "\" from the collection\n";
	}
	else {
		std::cout << "Unable to find \"" << name << "\" in the collection. Please try again\n";
	}
	// Add a sleep so the user can read the remove operation result
	Sleep(3000);
}

void handleSave(GameCollection& collection, std::string filepath) 
{
	std::cout << "\nSaving game collection...\n";
	if (collection.saveCollection(filepath)) {
		std::cout << "Game collection saved successfully";
	}
	else {
		std::cout << "Failed to save game collection. Please try again\a";
	}
	// Add a sleep so the user can read the save operation output
	Sleep(3000);
}