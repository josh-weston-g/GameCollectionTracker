#include "Game.h"

// Constructor to set up game object
Game::Game(std::string name, std::string releaseDate, std::string genre, double rating) :
	name(name), releaseDate(releaseDate), genre(genre), rating(rating) {}

// Return name of the game
std::string Game::getName() const {
	return name;
}

// Return release date of game
std::string Game::getReleaseDate() const {
	return releaseDate;
}

// Return genre of game
std::string Game::getGenre() const {
	return genre;
}

// Return rating of game
double Game::getRating() const {
	return rating;
}

// Update name of game
void Game::updateName(std::string newName) {
	name = newName;
}

// Update release date of game
void Game::updateReleaseDate(std::string newDate) {
	releaseDate = newDate;
}

// Update genre of game
void Game::updateGenre(std::string newGenre) {
	genre = newGenre;
}

// Update rating of game
void Game::updateRating(double newRating) {
	rating = newRating;
}