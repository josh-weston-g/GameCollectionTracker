#pragma once
#include <string>

// Main Game class header file
// This outlines the shape of the Game class
// This represents what a standard game object looks like

class Game {
public:
	Game(std::string name, std::string releaseDate, std::string genre, float rating);
	std::string getName() const;
	std::string getReleaseDate() const;
	std::string getGenre() const;
	float getRating() const;
	void updateName(std::string newName);
	void updateReleaseDate(std::string newDate);
	void updateGenre(std::string newGenre);
	void updateRating(float newRating);

private:
	std::string name;
	std::string releaseDate;
	std::string genre;
	float rating;
};