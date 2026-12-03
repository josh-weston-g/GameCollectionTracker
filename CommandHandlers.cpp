#include <iostream>
#include <string>
#include <stdexcept>
#include <Windows.h>
#include <cstdlib>
#include <cctype>
#include <ctime>
#include "CommandHandlers.h"

// Helper function to get the game name from the user
// Stops user from entering a name that is only white space
static std::string getNameFromUser()
{	
	std::string name;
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

	return name;
}

// Helper function to get the rating from the user
// Checks that a valid double was entered and in the range 0.0 - 10.0
static double getRatingFromUser()
{
	// Get rating. This can be blank, but if so, rating must remain -1
	// We also must check that the rating entered is a number between 0.0 and 10.0
	// User enters a rating and we store it as a string. We attempt to convert it to a double. If this fails then it was an ivalid input
	// It this succeeds, then we check the range of the input
	double rating = -1.0;
	bool isValid = false;      // Condition for checking that the input was valid, runs the while loop
	bool isValidNote = true;  // Condition for checking that the input was valid, used to print "Invalid Input" if the user continues to enter invalid rating

	while (!isValid) {
		if (!isValidNote) {
			std::cout << "Invalid input, please make sure you enter a number between 0.0 - 10.0\n";
		}
		std::cout << "Rating - between 0.0 - 10.0 (press enter to leave blank): ";
		std::string ratingCheck;
		std::getline(std::cin, ratingCheck);

		// Remove any trailing whitespaces as std::stod will pick these up and our input validation logic will treat this as invalid
		ratingCheck.erase(ratingCheck.find_last_not_of(" \t\n\r") + 1);

		// Allow blank ratings
		if (ratingCheck == "") {
			isValid = true;
			continue;
		}

		// Attempt to convert the rating from a string to a double
		// If this fails then we know it was an invalid input
		double tempRating;
		std::size_t inputCharacters; // Used to check the length on the input string because std::stod can turn something like "8.5abc" into a double
		try {
			tempRating = std::stod(ratingCheck, &inputCharacters);
		}
		catch (const std::invalid_argument& e) {
			isValidNote = false;
			continue;
		}
		catch (const std::out_of_range& e) {
			isValidNote = false;
			continue;
		}

		// Check that the correct amount of characters were actually entered compared to what was converted
		// This checks for things such as "8.5abc" -> 8.5
		if (inputCharacters != ratingCheck.length()) {
			isValidNote = false;
			continue;
		}

		// Check the range of the rating
		if (tempRating >= 0.0 && tempRating <= 10.0) {
			rating = tempRating;
			isValid = true;
		}
		else {
			isValidNote = false;
		}
	}

	return rating;
}

// Helper function to validate the date input
// This is a basic function that checks for 'dd/mm/yyyy' format and valid day and month ranges
// as well as the number of days are correct relavent to the month and that the year is not in the future
static bool isValidDate(std::string date)
{
	// Check that the length of the date is correct - should be 8
	if (date.length() != 10) {
		return false;
	}

	// Check the date contains '/' at index 2 and 5
	if (date.at(2) != '/' || date.at(5) != '/') {
		return false;
	}

	// Check that the day, month, and year are actually made up of digits
	// We skip indexes 2 and 5 as these are our '/' characters
	for (int i = 0; i < 10; i++) {
		if (i != 2 && i != 5) {
			if (!std::isdigit(date.at(i))) {
				return false;
			}
		}
	}

	// Extract the day, month, and year and convert them to ints so we can check their range
	int day = std::stoi(date.substr(0, 2));
	int month = std::stoi(date.substr(3, 2));
	int year = std::stoi(date.substr(6, 4));

	// Check the ranges of the days and months
	if (day <= 0 || day > 31) {
		return false;
	}
	if (month <= 0 || month > 12) {
		return false;
	}

	// Check that the date is within the correct range for the relavant month
	// Don't need to check for days in months with 31 days as we already check that the day is less than or eqaul to 31 
	// February
	if (month == 2) {
		if (day > 29) {
			return false;
		}
	}
	// April, June, September, November
	else if (month == 4 || month == 6 || month == 9 || month == 11) {
		if (day > 30) {
			return false;
		}
	}

	// Check that the year is in the past
	std::time_t now = std::time(nullptr);
	std::tm local{};
	localtime_s(&local, &now);
	int currentYear = local.tm_year + 1900;

	if (year > currentYear) {
		return false;
	}

	return true;
}

// Add a game to the collection
void handleAdd(GameCollection& collection)
{
	std::string name, releaseDate, genre;
	double rating;

	std::cout << "\nYou have chosen add. Please enter the new game information.\n";

	// Get the game name from the user
	name = getNameFromUser();

	// Get release date. This can be blank
	// We must check that the date entered is in a valid format so we loop until the date is either left blank or valid
	bool validDateInput = false;
	while (!validDateInput) {
		std::cout << "Release Date - dd/mm/yyyy (press enter to leave blank): ";
		std::getline(std::cin, releaseDate);

		// if input is blank or a valid date, exit the loop
		if (releaseDate == "" || isValidDate(releaseDate)) {
			validDateInput = true;
		}
		else {
			std::cout << "Invalid date format. Please enter in the form 'dd/mm/yyyy'\n";
		}
	}

	// Get genre. This can be blank
	std::cout << "Genre (press enter to leave blank): ";
	std::getline(std::cin, genre);

	// Get rating - we check to make sure the entered rating is valid using getRatingFromUser()
	rating = getRatingFromUser();

	// Add the validated game information to the collection
	collection.addGame(name, releaseDate, genre, rating);
}

// Search for a game
void handleSearch(GameCollection& collection)
{
	std::cout << "\nYou have chosen search. Please enter the name of the game you would like to search for.\n";

	// Get the game name from the user
	std::string name = getNameFromUser();

	// Clear the screen and display the searched game
	// User will then press enter to leave the search result display
	std::system("cls");
	collection.searchGame(name);
	std::cout << "\nPress enter to return to main screen";
	std::cin.get();
}

// Handle updating a game
void handleUpdate(GameCollection& collection)
{
	std::cout << "\nYou have chosen update. Please enter the name of the game you would like to update.\n";

	std::string name;
	
	// Make sure the game can be found
	bool isFound = true;
	while (!collection.containsGame(name)) {
		if (!isFound) {
			std::cout << "Can't find \"" << name << "\" in collection. Please try again.\n";
		}
		name = getNameFromUser();
		isFound = false;
	}

	// Display option menu for updating a game
	std::system("cls");
	std::cout << "Updating \"" << name << "\". Please select the field you would like to update\n";
	std::cout << "1. Game Name (name)\n"
			  << "2. Release Date (date)\n"
			  << "3. Genre (genre)\n"
			  << "4. Rating (rating)\n"
			  << "5. Return (exit)\n";

	// Get the chosen option from the user and ensure its valid
	std::string command;
	bool validCommand = false;
	// Use a while loop to keep asking the user for a command until they enter a valid one
	while (!validCommand) {
		std::cout << "Option: ";
		std::getline(std::cin, command);

		if (command == "name" || command == "1" ||command == "date" || command == "2" || command == "genre" || command == "3" || command == "rating" || command == "4" || command == "exit" || command == "5") {
			validCommand = true;
		}
		else {
			std::cout << "Invalid option. Please enter one of the four options.\n";
		}
	}

	// Check which command was selected and handle that update
	// User is allowed to enter empty details except for name which must always have a value
	std::system("cls");

	// Update name field
	if (command == "name" || command == "1") {
		std::cout << "Updating name for \"" << name << "\"\n";
		std::cout << "Please enter the new game name\n";
		std::string newName = getNameFromUser();

		// Update the relevent Game object
		if (collection.updateGame(name, GameField::name, newName)) {
			std::cout << "Successfully updated name from \"" << name << "\" to \"" << newName << "\"\n";
			Sleep(3000);
			return;
		}
	}
	// Update release date field
	else if (command == "date" || command == "2") {
		std::string newDate;
		std::cout << "Updating release date for \"" << name << "\"\n";

		// Get new release date. This can be blank
		// We must check that the date entered is in a valid format so we loop until the date is either left blank or valid
		bool validDateInput = false;
		while (!validDateInput) {
			std::cout << "New Release Date - dd/mm/yyyy (press enter to leave blank): ";
			std::getline(std::cin, newDate);

			// if input is blank or a valid date, exit the loop
			if (newDate == "" || isValidDate(newDate)) {
				validDateInput = true;
			}
			else {
				std::cout << "Invalid date. Please enter in the form 'dd/mm/yyyy'\n";
			}
		}

		// Update the relevent Game object
		if (collection.updateGame(name, GameField::releaseDate, newDate)) {
			if (newDate == "") {
				std::cout << "Succesfully removed release date for \"" << name << "\"\n";
			}
			else {
				std::cout << "Successfully updated release date to " << newDate << " for \"" << name << "\"\n";
			}
			Sleep(3000);
			return;
		}
	}
	// Update genre field
	else if (command == "genre" || command == "3") {
		std::string newGenre;
		std::cout << "Updating genre for \"" << name << "\"\n";

		// Get the new genre - this can be left blank
		std::cout << "New Genre (press enter to leave blank): ";
		std::getline(std::cin, newGenre);

		// Update the relevent Game object
		if (collection.updateGame(name, GameField::genre, newGenre)) {
			if (newGenre == "") {
				std::cout << "Successfully removed genre for \"" << name << "\"\n";
			}
			else {
				std::cout << "Successfully updated genre to " << newGenre << " for \"" << name << "\"\n";
			}
			Sleep(3000);
			return;
		}
	}
	// Update rating field
	else if (command == "rating" || command == "4") {
		double newRating;
		std::cout << "Updating rating for \"" << name << "\"\n";
		std::cout << "Please enter the new rating\n";

		// Get the new rating
		newRating = getRatingFromUser();

		// Update the relevent game object
		if (collection.updateGame(name, GameField::rating, newRating)) {
			if (newRating == -1.0) {
				std::cout << "Successfully removed rating for \"" << name << "\"\n";
			}
			else {
				std::cout << "Successfully updated rating to " << newRating << " for \"" << name << "\"\n";
			}
			Sleep(3000);
			return;
		}
	}
	// Exit the update section if user enters "exit"
	else if (command == "exit" || command == "5") {
		return;
	}
}

// Remove a game from the collection
void handleRemove(GameCollection& collection)
{
	std::cout << "\nYou have chosen remove. Please enter the name of the game you would like to remove.\n";

	// Get the game name from the user
	std::string name = getNameFromUser();

	// Check that we are able to find the game entered, tell the user if we can't and return to default section
	if (collection.removeGame(name)) {
		std::cout << "Successfully removed \"" << name << "\" from the collection\n";
	}
	else {
		std::cout << "Unable to find \"" << name << "\" in the collection. Please try again\n";
	}
	// Add a sleep so the user can read the remove operation result
	Sleep(3000);
}

// Save the collection - takes the filepath for the CSV to save to as a parameter
void handleSave(GameCollection& collection, std::string filepath) 
{
	std::cout << "\nSaving game collection...\n";
	
	// Check that we successfully saved the collection
	if (collection.saveCollection(filepath)) {
		std::cout << "Game collection saved successfully";
	}
	else {
		std::cout << "Failed to save game collection. Please try again\a";
	}
	// Add a sleep so the user can read the save operation output
	Sleep(3000);
}