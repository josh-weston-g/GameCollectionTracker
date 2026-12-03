#pragma once

#include "GameCollection.h"

//////////////////////////////////////////////////////
// This file shows examples of procedural programming
//////////////////////////////////////////////////////

// Handle all user interaction. The GameCollection is passed by reference so we can manipulate the original object
void handleAdd(GameCollection& collection);
void handleSearch(GameCollection& collection);
void handleUpdate(GameCollection& collection);
void handleRemove(GameCollection& collection);
void handleSave(GameCollection& collection, std::string filepath);