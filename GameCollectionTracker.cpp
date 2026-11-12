// GameCollectionTracker.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include "Game.h"

// Temp helper function to print game details
void printGame(Game game) {
    std::cout << "==========================================\n";
    std::cout << "Name: " << game.getName() << std::endl;
    std::cout << "Release Date: " << game.getReleaseDate() << std::endl;
    std::cout << "Genre: " << game.getGenre() << std::endl;
    std::cout << "Rating: " << game.getRating() << std::endl;
    std::cout << "==========================================\n";
}   

int main()
{
    std::cout << "Testing Game class\n";
    Game game1("Overwatch");
    std::cout << "\nGame class created\n";
    printGame(game1);
    
    game1.updateReleaseDate("03/11/2015");
    printGame(game1);
    game1.updateGenre("Shooter");
    printGame(game1);
    game1.updateRating(9.8);
    printGame(game1);
}
