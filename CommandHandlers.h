#pragma once

#include "GameCollection.h"

// Handle adding a new game. The game collection is passed by refernce so the function can interact with the actual running instance
void handleAdd(GameCollection& collection);
void handleSearch(GameCollection& collection);
void handleUpdate(GameCollection& collection);
void handleRemove(GameCollection& collection);
void handleSave(GameCollection& collection, std::string filepath);