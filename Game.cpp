#include "Game.h"

Game::Game(std::string name, std::string releaseDate, std::string genre, double rating) :
	name(name), releaseDate(releaseDate), genre(genre), rating(rating) {}

std::string Game::getName() const {
	return name;
}

std::string Game::getReleaseDate() const {
	return releaseDate;
}

std::string Game::getGenre() const {
	return genre;
}

double Game::getRating() const {
	return rating;
}

void Game::updateName(std::string newName) {
	name = newName;
}

void Game::updateReleaseDate(std::string newDate) {
	releaseDate = newDate;
}

void Game::updateGenre(std::string newGenre) {
	genre = newGenre;
}

void Game::updateRating(double newRating) {
	rating = newRating;
}