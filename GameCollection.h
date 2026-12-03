#pragma once
#include <vector>
#include <string>
#include "Game.h"

////////////////////////////////////////////
// This file shows examples of abstraction
////////////////////////////////////////////

// enum class for the different game fields that can be updated. This helps with type safety when the user updates a game
enum class GameField {
	name,
	releaseDate,
	genre,
	rating
};

// Main GameCollection class header file
// This outlines the shape of the GameCollection class
// This class is the main interaction point of the application
// All data flows through this class, all user interaction happens outside the class
// This class contains all currently loaded games using a vector containing Game objects
// The vector is an example of scalability
// When the application first runs, an instance is made of this class, and then all game details are loaded
// from the CSV file and Game objects are created from each line the CSV file

class GameCollection {
public:
	bool loadCollection(std::string filepath);
	void printGames() const;
	void addGame(std::string name, std::string releaseDate = "", std::string genre = "", double rating = -1.0); // name is the only required argument so we use default arguments
	void searchGame(std::string name);
	bool updateGame(std::string name, GameField field, std::string newValue);
	bool updateGame(std::string name, GameField field, double newValue);  // overload these functions so we can either enter a string or float depending on what we update
	bool removeGame(std::string name);
	bool saveCollection(std::string filepath);
	bool containsGame(std::string& name) const;

private:
	std::vector<Game> gameList;
	int findGameIndex(std::string name) const;
};